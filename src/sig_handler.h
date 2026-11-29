#pragma once

#include <cstdint>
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
    std::vector<ATSigTypeEntry> type_table;
    std::vector<ATSigDeclEntry> decl_table;

    // Lookup declaration by name → type index.
    std::optional<uint32_t> findDeclTypeIndex(const std::string& name) const;

    // Get type by index (nullptr if out of range).
    const ATSigTypeEntry* getType(uint32_t index) const;
};

// Reader for the new packed .at.sigs binary format (version 5).
// Layout: [ATSigHeader][decl_data][type_data]
class ATSigReader {
public:
    // Parse a .at.sigs binary blob into ATSigModule.
    // Returns true on success, false on malformed data.
    static bool read(const std::vector<uint8_t>& data, ATSigModule& out);
};

} // namespace at
