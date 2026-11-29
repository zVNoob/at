#include "sig_handler.h"

#include <cstring>
#include <iostream>

namespace at {

static uint8_t read_u8(const uint8_t* p) { return *p; }
static uint16_t read_u16(const uint8_t* p) {
    uint16_t v;
    memcpy(&v, p, 2);
    return v;
}
static uint32_t read_u32(const uint8_t* p) {
    uint32_t v;
    memcpy(&v, p, 4);
    return v;
}

std::optional<uint32_t> ATSigModule::findDeclTypeIndex(
    const std::string& name) const {
    for (const auto& d : decl_table) {
        if (d.name == name) return d.type_index;
    }
    return std::nullopt;
}

const ATSigTypeEntry* ATSigModule::getType(uint32_t index) const {
    if (index < type_table.size()) return &type_table[index];
    return nullptr;
}

bool ATSigReader::read(const std::vector<uint8_t>& data, ATSigModule& out) {
    out = ATSigModule{};

    if (data.size() < sizeof(ATSigHeader)) {
        std::cerr << "sig_handler: data too small for header\n";
        return false;
    }

    const uint8_t* p = data.data();
    const uint8_t* end = data.data() + data.size();

    // --- Parse header ---
    uint32_t magic = read_u32(p);
    p += 4;
    uint16_t version = read_u16(p);
    p += 2;
    uint32_t decl_length = read_u32(p);
    p += 4;

    if (magic != 0x47535441u) {
        std::cerr << "sig_handler: bad magic 0x" << std::hex << magic
                  << std::dec << "\n";
        return false;
    }
    if (version != 5) {
        std::cerr << "sig_handler: unsupported version " << version << "\n";
        return false;
    }

    out.version = version;

    // --- Parse decl_data ---
    if (static_cast<size_t>(decl_length) >
        static_cast<size_t>(end - p)) {
        std::cerr << "sig_handler: decl_data truncated\n";
        return false;
    }

    const uint8_t* decl_start = p;
    const uint8_t* decl_end = p + decl_length;

    while (p < decl_end) {
        // Minimum entry: type_off(4) + flags(1) + name_len(2) = 7 bytes
        if (p + 7 > decl_end) break;

        uint32_t type_off = read_u32(p);
        p += 4;
        ATSigFlag flags = static_cast<ATSigFlag>(read_u8(p));
        p += 1;
        uint16_t name_len = read_u16(p);
        p += 2;

        if (p + name_len > decl_end) break;
        std::string name(reinterpret_cast<const char*>(p), name_len);
        p += name_len;

        out.decl_table.push_back({type_off, flags, name});
    }

    p = decl_end;

    // --- Parse type_data ---
    const uint8_t* type_start = p;
    const uint8_t* type_end = end;

    // Map from absolute byte offset in final blob → type index.
    // This is used to remap patched absolute offsets back to type indices.
    // type_entry_offsets[i] = position_in_type_data[i] + sizeof(ATSigHeader) +
    //                         decl_length
    std::map<uint32_t, uint32_t> absOffsetToTypeIndex;

    size_t typeDataCursor = 0;
    while (p < type_end) {
        uint32_t typeIndex = static_cast<uint32_t>(out.type_table.size());
        uint32_t absOffset =
            sizeof(ATSigHeader) + decl_length +
            static_cast<uint32_t>(typeDataCursor);
        absOffsetToTypeIndex[absOffset] = typeIndex;

        ATSigTypeEntry entry;
        entry.tag = static_cast<ATSigTag>(read_u8(p));
        entry.index = typeIndex;
        p += 1;
        typeDataCursor += 1;

        switch (entry.tag) {
            case ATSigTag::PRIM_VOID:
            case ATSigTag::PRIM_INT:
            case ATSigTag::PRIM_DECIMAL:
            case ATSigTag::PRIM_STRING:
                // [tag:1B] — nothing more
                break;

            case ATSigTag::ARRAY:
            case ATSigTag::POINTER: {
                // [tag:1B][target_off:4B]
                if (p + 4 > type_end) {
                    std::cerr << "sig_handler: truncated ARRAY/POINTER\n";
                    return false;
                }
                uint32_t target_abs = read_u32(p);
                p += 4;
                typeDataCursor += 4;
                entry.target_type_index = target_abs; // temporary, remapped later
                break;
            }

            case ATSigTag::FUNC: {
                // [tag:1B][ret_off:4B][param_count:4B][param_offs:4B*N]
                if (p + 8 > type_end) {
                    std::cerr << "sig_handler: truncated FUNC header\n";
                    return false;
                }
                uint32_t ret_abs = read_u32(p);
                p += 4;
                typeDataCursor += 4;
                uint32_t param_count = read_u32(p);
                p += 4;
                typeDataCursor += 4;
                entry.return_type_index = ret_abs; // temporary
                entry.param_count = param_count;
                entry.param_type_indices.resize(param_count);
                for (uint32_t i = 0; i < param_count; ++i) {
                    if (p + 4 > type_end) {
                        std::cerr << "sig_handler: truncated FUNC param\n";
                        return false;
                    }
                    uint32_t param_abs = read_u32(p);
                    p += 4;
                    typeDataCursor += 4;
                    entry.param_type_indices[i] = param_abs; // temporary
                }
                break;
            }

            case ATSigTag::CLASS: {
                // [tag:1B][ctor_off:4B][parent_count:4B][parents:4B*P]
                // [field_count:4B][fields...]
                if (p + 5 > type_end) {
                    std::cerr << "sig_handler: truncated CLASS header\n";
                    return false;
                }
                uint32_t ctor_abs = read_u32(p);
                p += 4;
                typeDataCursor += 4;
                uint32_t parent_count = read_u32(p);
                p += 4;
                typeDataCursor += 4;
                entry.constructor_type_index = ctor_abs; // temporary
                entry.parent_count = parent_count;
                entry.parent_type_indices.resize(parent_count);
                for (uint32_t i = 0; i < parent_count; ++i) {
                    if (p + 4 > type_end) {
                        std::cerr << "sig_handler: truncated CLASS parent\n";
                        return false;
                    }
                    uint32_t parent_abs = read_u32(p);
                    p += 4;
                    typeDataCursor += 4;
                    entry.parent_type_indices[i] = parent_abs; // temporary
                }
                if (p + 4 > type_end) {
                    std::cerr << "sig_handler: truncated CLASS field_count\n";
                    return false;
                }
                uint32_t field_count = read_u32(p);
                p += 4;
                typeDataCursor += 4;
                entry.field_count = field_count;
                for (uint32_t i = 0; i < field_count; ++i) {
                    // ATSigTypeMember: [type_off:4B][flags:1B][name_len:2B][name:N]
                    if (p + 7 > type_end) {
                        std::cerr << "sig_handler: truncated CLASS field\n";
                        return false;
                    }
                    uint32_t field_type_abs = read_u32(p);
                    p += 4;
                    typeDataCursor += 4;
                    ATSigTypeEntry::Field f;
                    f.type_index = field_type_abs; // temporary
                    f.flags = static_cast<ATSigFlag>(read_u8(p));
                    p += 1;
                    typeDataCursor += 1;
                    uint16_t field_name_len = read_u16(p);
                    p += 2;
                    typeDataCursor += 2;
                    if (p + field_name_len > type_end) {
                        std::cerr << "sig_handler: truncated CLASS field name\n";
                        return false;
                    }
                    f.name = std::string(reinterpret_cast<const char*>(p),
                                         field_name_len);
                    p += field_name_len;
                    typeDataCursor += field_name_len;
                    entry.fields.push_back(std::move(f));
                }
                break;
            }

            case ATSigTag::TEMPLATE_PLACEHOLDER: {
                // [tag:1B][constraint_count:4B][constraint_bytes...]
                if (p + 4 > type_end) {
                    std::cerr << "sig_handler: truncated TEMPLATE_PLACEHOLDER\n";
                    return false;
                }
                uint32_t constraint_count = read_u32(p);
                p += 4;
                typeDataCursor += 4;
                entry.constraint_count = constraint_count;
                for (uint32_t i = 0; i < constraint_count; ++i) {
                    if (p + 1 > type_end) {
                        std::cerr << "sig_handler: truncated constraint tag\n";
                        return false;
                    }
                    uint8_t c_tag = read_u8(p);
                    p += 1;
                    typeDataCursor += 1;
                    ATSigConstraint c;
                    c.kind = c_tag;
                    if (c_tag == 0) {
                        // ConstraintMember: [tag:1B][sig_off:4B][name_len:2B][name:N]
                        if (p + 6 > type_end) {
                            std::cerr
                                << "sig_handler: truncated ConstraintMember\n";
                            return false;
                        }
                        uint32_t sig_abs = read_u32(p);
                        p += 4;
                        typeDataCursor += 4;
                        c.target_index = sig_abs; // temporary
                        uint16_t name_len = read_u16(p);
                        p += 2;
                        typeDataCursor += 2;
                        if (p + name_len > type_end) {
                            std::cerr
                                << "sig_handler: truncated ConstraintMember name\n";
                            return false;
                        }
                        c.name = std::string(reinterpret_cast<const char*>(p),
                                             name_len);
                        p += name_len;
                        typeDataCursor += name_len;
                    } else {
                        // ConstraintTrait: [tag:1B][trait_off:4B]
                        if (p + 4 > type_end) {
                            std::cerr
                                << "sig_handler: truncated ConstraintTrait\n";
                            return false;
                        }
                        uint32_t trait_abs = read_u32(p);
                        p += 4;
                        typeDataCursor += 4;
                        c.target_index = trait_abs; // temporary
                    }
                    entry.constraints.push_back(std::move(c));
                }
                break;
            }

            case ATSigTag::TEMPLATE:
            case ATSigTag::INSTANTIATED_TEMPLATE: {
                // [tag:1B][target_off:4B][count:4B][args:4B*M]
                if (p + 8 > type_end) {
                    std::cerr << "sig_handler: truncated TEMPLATE header\n";
                    return false;
                }
                uint32_t target_abs = read_u32(p);
                p += 4;
                typeDataCursor += 4;
                uint32_t count = read_u32(p);
                p += 4;
                typeDataCursor += 4;
                if (entry.tag == ATSigTag::TEMPLATE) {
                    entry.templated_type_index = target_abs; // temporary
                    entry.tmpl_param_count = count;
                    entry.tmpl_param_type_indices.resize(count);
                } else {
                    entry.template_index = target_abs; // temporary
                    entry.tmpl_type_count = count;
                    entry.tmpl_type_indices.resize(count);
                }
                for (uint32_t i = 0; i < count; ++i) {
                    if (p + 4 > type_end) {
                        std::cerr << "sig_handler: truncated TEMPLATE arg\n";
                        return false;
                    }
                    uint32_t arg_abs = read_u32(p);
                    p += 4;
                    typeDataCursor += 4;
                    if (entry.tag == ATSigTag::TEMPLATE) {
                        entry.tmpl_param_type_indices[i] = arg_abs; // temporary
                    } else {
                        entry.tmpl_type_indices[i] = arg_abs; // temporary
                    }
                }
                break;
            }

            default:
                std::cerr << "sig_handler: unknown type tag "
                          << static_cast<uint32_t>(entry.tag) << "\n";
                return false;
        }

        out.type_table.push_back(std::move(entry));
    }

    // --- Remap absolute offsets → type indices ---
    auto resolveAbsOffset = [&](uint32_t absOffset) -> uint32_t {
        auto it = absOffsetToTypeIndex.find(absOffset);
        if (it != absOffsetToTypeIndex.end()) return it->second;
        return 0; // fallback to type 0 (prim void) on missing
    };

    for (auto& entry : out.type_table) {
        switch (entry.tag) {
            case ATSigTag::ARRAY:
            case ATSigTag::POINTER:
                entry.target_type_index =
                    resolveAbsOffset(entry.target_type_index);
                break;
            case ATSigTag::FUNC:
                entry.return_type_index =
                    resolveAbsOffset(entry.return_type_index);
                for (auto& pi : entry.param_type_indices)
                    pi = resolveAbsOffset(pi);
                break;
            case ATSigTag::CLASS:
                entry.constructor_type_index =
                    resolveAbsOffset(entry.constructor_type_index);
                for (auto& pi : entry.parent_type_indices)
                    pi = resolveAbsOffset(pi);
                for (auto& f : entry.fields)
                    f.type_index = resolveAbsOffset(f.type_index);
                break;
            case ATSigTag::TEMPLATE_PLACEHOLDER:
                for (auto& c : entry.constraints)
                    c.target_index = resolveAbsOffset(c.target_index);
                break;
            case ATSigTag::TEMPLATE:
                entry.templated_type_index =
                    resolveAbsOffset(entry.templated_type_index);
                for (auto& pi : entry.tmpl_param_type_indices)
                    pi = resolveAbsOffset(pi);
                break;
            case ATSigTag::INSTANTIATED_TEMPLATE:
                entry.template_index =
                    resolveAbsOffset(entry.template_index);
                for (auto& ti : entry.tmpl_type_indices)
                    ti = resolveAbsOffset(ti);
                break;
            default:
                break;
        }
    }

    // Patch decl_table type_offsets (also stored as absolute offsets)
    for (auto& d : out.decl_table) {
        d.type_index = resolveAbsOffset(d.type_index);
    }

    return true;
}

} // namespace at
