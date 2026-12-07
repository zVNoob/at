#pragma once

#include <cstdint>
#include <iostream>
#include <span>
#include <string>
#include <vector>
#include <map>
#include <optional>

#include "../std_modules/at_sigs.h"

namespace at {

// A parsed constraint on a template parameter (inside TEMPLATE_PLACEHOLDER).
struct ATSigConstraint {
    uint8_t kind;           // 0 = member constraint, 1 = trait constraint
    uint32_t target_index;  // type index into type_table (after remapping)
    std::string name;       // method/operator name for member constraints
};

// A parsed type entry from .at.sigs type_data section.
struct ATSigTypeEntry {
    ATSigTag tag;
    uint32_t index;                 // index in type table (0-based)

    // PRIM_*: no extra fields

    // ARRAY / POINTER
    uint32_t target_type_index = 0;

    // FUNC
    uint32_t return_type_index = 0;
    uint32_t param_count = 0;
    std::vector<uint32_t> param_type_indices;

    // CLASS
    uint32_t constructor_type_index = 0;
    uint32_t parent_count = 0;
    std::vector<uint32_t> parent_type_indices;
    uint32_t field_count = 0;
    struct Field {
        uint32_t type_index;
        uint32_t field_offset;  // byte offset in module object struct (for direct field access)
        ATSigFlag flags;
        std::string name;
    };
    std::vector<Field> fields;

    // TEMPLATE_PLACEHOLDER
    uint32_t constraint_count = 0;
    std::vector<ATSigConstraint> constraints;

    // TEMPLATE
    uint32_t templated_type_index = 0;
    uint32_t tmpl_param_count = 0;
    std::vector<uint32_t> tmpl_param_type_indices;

    // INSTANTIATED_TEMPLATE
    uint32_t template_index = 0;
    uint32_t tmpl_type_count = 0;
    std::vector<uint32_t> tmpl_type_indices;

    // VARIANT
    uint32_t variant_field_count = 0;
    struct VariantMember {
        uint32_t type_index;       // type table index, or UINT32_MAX for unit members
        std::string name;
    };
    std::vector<VariantMember> variant_members;
};

// A parsed declaration from .at.sigs decl_data section.
struct ATSigDeclEntry {
    uint32_t type_index;        // index into type table (after remapping)
    ATSigFlag flags;
    std::string name;
};

// A complete parsed .at.sigs module.
struct ATSigModule {
    uint16_t version = 0;
    // Type index into type_table of the module entry point's FUNC type
    // (parsed from v1 header main_type_off, remapped to type-table index).
    uint32_t main_type_index = 0;
    // Entry point name parsed from v1 header main_name.
    std::string main_name;
    std::vector<ATSigTypeEntry> type_table;
    std::vector<ATSigDeclEntry> decl_table;

    // Lookup declaration by name → type index.
    std::optional<uint32_t> findDeclTypeIndex(const std::string& name) const;

    // Get type by index (nullptr if out of range).
    const ATSigTypeEntry* getType(uint32_t index) const;
};

// Reader for the new packed .at.sigs binary format (version 1).
// Layout: [ATSigHeader][decl_data][type_data]
class ATSigReader {
public:
    // Parse a .at.sigs binary blob into ATSigModule.
    // Returns true on success, false on malformed data.
    static bool read(const std::vector<uint8_t>& data, ATSigModule& out);
};

// Writer for the new packed .at.sigs binary format (version 1).
// Builds the blob at runtime (unlike emit_atsig_section which is consteval).
class ATSigWriter {
public:
    ATSigWriter() = default;

    // Register a type entry. Returns the type index for later references.
    // name is empty for anonymous types.
    template <typename T>
    uint32_t add_type(std::string_view name, const T& type_obj) {
        for (uint32_t i = 0; i < names_.size(); ++i) {
            if (names_[i] == "") continue;
            if (names_[i] == name) {
                std::cerr << "sig_handler: duplicate type name '" << name << "'\n";
                return static_cast<uint32_t>(-1);
            }
        }
        names_.push_back(std::string(name));
        type_entry_offsets_.push_back(static_cast<uint32_t>(type_data_.size()));

        auto bytes = type_to_bytes(type_obj);
        for (uint32_t i = 0; i < sizeof(T); ++i) {
            type_data_.push_back(bytes[i]);
        }
        return static_cast<uint32_t>(names_.size() - 1);
    }

    // Shorthand for anonymous types.
    template <typename T>
    uint32_t add_type(const T& type_obj) {
        return add_type("", type_obj);
    }

    // Register a declaration (compile-time string literal version).
    template <uint32_t N>
    void add_decl(const char (&name)[N], ATSigFlag flag, uint32_t type_idx) {
        std::string_view name_str(name, N);
        for (uint32_t i = 0; i < decl_names_.size(); ++i) {
            if (name_str == decl_names_[i]) {
                std::cerr << "sig_handler: duplicate decl name '" << name_str << "'\n";
                return;
            }
        }
        decl_names_.push_back(std::string(name_str));
        auto blob = type_to_bytes(ATSigDeclEntry{type_idx, flag, std::string(name)});
        for (uint32_t i = 0; i < blob.size(); ++i) {
            decl_data_.push_back(blob[i]);
        }
    }

    // Register a declaration (runtime string version).
    // Format matches ATSigRegistry::add_decl():
    //   [type_off:4B][flags:1B][name_len:2B][name:N]
    void add_decl(std::string_view name, ATSigFlag flag, uint32_t type_idx);

    // --- Raw byte builders for dynamic sizes (runtime codegen) ---

    // Append a primitive type record: [tag:1B]
    uint32_t addPrimType(std::string_view name, ATSigTag tag);

    // Append a function type record:
    // [tag:1B][ret_off:4B][param_count:4B][param_offs:4B*N]
    uint32_t addFuncType(std::string_view name,
                         uint32_t returnTypeIdx,
                         std::span<const uint32_t> paramTypeIdxs);

    // Append an array type record: [tag:1B][elem_off:4B]
    uint32_t addArrayType(std::string_view name, uint32_t elemTypeIdx);

    // Append a pointer type record: [tag:1B][elem_off:4B]
    uint32_t addPointerType(std::string_view name, uint32_t elemTypeIdx);

    // Append a future type record: [tag:1B][elem_off:4B]
    uint32_t addFutureType(std::string_view name, uint32_t elemTypeIdx);

    // Append a future type record: [tag:1B][elem_off:4B]

    // Append a class type record:
    // [tag:1B][ctor_off:4B][parent_count:4B][parents:4B*P]
    // [field_count:4B][fields...]
    // Each field: [type_off:4B][flags:1B][name_len:2B][name:N]
    uint32_t addClassType(std::string_view name,
                          uint32_t ctorTypeIdx,
                          std::span<const uint32_t> parentTypeIdxs,
                          std::vector<std::tuple<uint32_t, ATSigFlag, std::string>> fields);

    // Append a template placeholder: [tag:1B][constraint_count:4B][constraints...]
    uint32_t addPlaceholderType(std::string_view name,
                                std::vector<std::tuple<uint8_t, uint32_t, std::string>> constraints);

    // Append a template declaration:
    // [tag:1B][target_off:4B][param_count:4B][param_offs:4B*M]
    // [field_count:4B][fields...]
    uint32_t addTemplateType(std::string_view name,
                             uint32_t templatedTypeIdx,
                             std::span<const uint32_t> tmplParamTypeIdxs,
                             std::vector<std::tuple<uint32_t, ATSigFlag, std::string>> fields);

    // Append an instantiated template:
    // [tag:1B][template_off:4B][arg_count:4B][arg_offs:4B*M]
    uint32_t addInstantiatedTemplateType(std::string_view name,
                                         uint32_t templateIdx,
                                         std::span<const uint32_t> tmplTypeIdxs);

    // Append a closure type record:
    // [tag:1B][ret_off:4B][num_user_params:2B][user_param_offs:4B*N]
    uint32_t addClosureType(std::string_view name,
                            uint32_t returnTypeIdx,
                            std::span<const uint32_t> userParamTypeIdxs);

    // Append a variant type record:
    // [tag:1B][field_count:4B][member:(type_off:4B,name_len:2B,name:N)*]
    // Unit members use type_idx = UINT32_MAX (ATSigTypeVariantMemberNoneTypeIndex).
    // memberIsUnit uses 0/1 values (uint8_t) since vector<bool> is not contiguous.
    uint32_t addVariantType(std::string_view name,
                            uint32_t fieldCount,
                            std::span<const uint32_t> memberTypeIdxs,
                            std::span<const std::string> memberNames,
                            std::span<const uint8_t> memberIsUnit);

    // Patch offsets and assemble [ATSigHeader][decl_data][type_data].
    // main_name and main_type_index are the v1 header entry-point metadata;
    // if empty/zero, they fall back to the first registered decl/type.
    std::vector<uint8_t> finalize(std::string_view main_name = "",
                                  uint32_t main_type_index = 0);

private:
    std::vector<std::string> names_;
    std::vector<uint8_t> type_data_;
    std::vector<uint8_t> decl_data_;
    std::vector<uint32_t> type_entry_offsets_;
    std::vector<std::string> decl_names_;

    static uint8_t read_u8(const uint8_t* p) { return *p; }
    static uint16_t read_u16(const uint8_t* p) {
        uint16_t v; memcpy(&v, p, 2); return v;
    }
    static uint32_t read_u32(const uint8_t* p) {
        uint32_t v; memcpy(&v, p, 4); return v;
    }
    static void write_u32(std::vector<uint8_t>& blob, size_t offset, uint32_t val) {
        blob[offset] = static_cast<uint8_t>(val & 0xFF);
        blob[offset + 1] = static_cast<uint8_t>((val >> 8) & 0xFF);
        blob[offset + 2] = static_cast<uint8_t>((val >> 16) & 0xFF);
        blob[offset + 3] = static_cast<uint8_t>((val >> 24) & 0xFF);
    }
    void correct_offsets(size_t header_size);
    void patch_decl();
    void patch_types();
};

} // namespace at
