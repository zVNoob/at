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

    if (data.size() < sizeof(ATSigHeader<0>)) {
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

    if (magic != 0x47535441u) {
        std::cerr << "sig_handler: bad magic 0x" << std::hex << magic
                  << std::dec << "\n";
        return false;
    }
    if (version != 1) {
        std::cerr << "sig_handler: unsupported version " << version << "\n";
        return false;
    }

    out.version = version;

    // v1 header: [magic:4B][version:2B][decl_length:4B][main_type_off:4B][main_name_len:2B][main_name:N]
    uint32_t decl_length = read_u32(p);
    p += 4;
    uint32_t main_type_off = read_u32(p);
    p += 4;
    uint16_t main_name_len = read_u16(p);
    p += 2;
    if (static_cast<size_t>(main_name_len) > static_cast<size_t>(end - p)) {
        std::cerr << "sig_handler: main_name truncated\n";
        return false;
    }
    std::string main_name_str(reinterpret_cast<const char*>(p), main_name_len);
    p += main_name_len;

    size_t header_size = p - data.data();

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
        // Format matches ATSigWriter::add_decl():
        //   [type_off:4B][flags:1B][name_len:2B][name:N]
        uint16_t name_len = read_u16(p);
        p += 2;

        if (p + name_len > decl_end) break;
        std::string name(reinterpret_cast<const char*>(p), name_len);
        p += name_len;

        out.decl_table.push_back({type_off, flags, name});
    }

    p = decl_end;

    out.main_name = main_name_str;
    out.main_type_index = main_type_off; // temporary absolute offset, remapped below

    // --- Parse type_data ---
    const uint8_t* type_start = p;
    const uint8_t* type_end = end;

    // Map from absolute byte offset in final blob → type index.
    // This is used to remap patched absolute offsets back to type indices.
    std::map<uint32_t, uint32_t> absOffsetToTypeIndex;

    size_t typeDataCursor = 0;
    while (p < type_end) {
        uint32_t typeIndex = static_cast<uint32_t>(out.type_table.size());
        uint32_t absOffset =
            static_cast<uint32_t>(header_size) + decl_length +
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
                if (p + 8 > type_end) {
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
                    // ATSigTypeMember: [type_off:4B][field_off:4B][flags:1B][name_len:2B][name:N]
                    if (p + 11 > type_end) {
                        std::cerr << "sig_handler: truncated CLASS field\n";
                        return false;
                    }
                    uint32_t field_type_abs = read_u32(p);
                    p += 4;
                    typeDataCursor += 4;
                    uint32_t field_off = read_u32(p);
                    p += 4;
                    typeDataCursor += 4;
                    ATSigTypeEntry::Field f;
                    f.type_index = field_type_abs; // temporary
                    f.field_offset = field_off;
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

            case ATSigTag::CLOSURE: {
                // [tag:1B][ret_off:4B][num_user_params:2B][user_param_offs:4B*N]
                // Fixed header after tag: 6 bytes (ret_off + num_user_params).
                // Parameter array is checked separately per entry.
                if (p + 6 > type_end) {
                    std::cerr << "sig_handler: truncated CLOSURE header\n";
                    return false;
                }
                uint32_t ret_abs = read_u32(p);
                p += 4;
                typeDataCursor += 4;
                entry.return_type_index = ret_abs; // temporary
                uint16_t num_user_params = read_u16(p);
                p += 2;
                typeDataCursor += 2;
                entry.param_count = num_user_params;
                entry.param_type_indices.resize(num_user_params);
                for (uint32_t i = 0; i < num_user_params; ++i) {
                    if (p + 4 > type_end) {
                        std::cerr << "sig_handler: truncated CLOSURE param\n";
                        return false;
                    }
                    uint32_t param_abs = read_u32(p);
                    p += 4;
                    typeDataCursor += 4;
                    entry.param_type_indices[i] = param_abs; // temporary
                }
                break;
            }

            case ATSigTag::FUTURE: {
                // [tag:1B][elem_type_off:4B]
                if (p + 4 > type_end) {
                    std::cerr << "sig_handler: truncated FUTURE header\n";
                    return false;
                }
                uint32_t elem_abs = read_u32(p);
                p += 4;
                typeDataCursor += 4;
                entry.target_type_index = elem_abs; // temporary
                break;
            }

            case ATSigTag::VARIANT: {
                // [tag:1B][field_count:4B][member:(type_off:4B,name_len:2B,name:N)*]
                if (p + 4 > type_end) {
                    std::cerr << "sig_handler: truncated VARIANT field_count\n";
                    return false;
                }
                uint32_t field_count = read_u32(p);
                p += 4;
                typeDataCursor += 4;
                entry.variant_field_count = field_count;
                for (uint32_t i = 0; i < field_count; ++i) {
                    // member: [type_off:4B][name_len:2B][name:N]
                    if (p + 6 > type_end) {
                        std::cerr << "sig_handler: truncated VARIANT member header\n";
                        return false;
                    }
                    uint32_t type_abs = read_u32(p);
                    p += 4;
                    typeDataCursor += 4;
                    uint16_t name_len = read_u16(p);
                    p += 2;
                    typeDataCursor += 2;
                    if (p + name_len > type_end) {
                        std::cerr << "sig_handler: truncated VARIANT member name\n";
                        return false;
                    }
                    std::string name(reinterpret_cast<const char*>(p), name_len);
                    p += name_len;
                    typeDataCursor += name_len;
                    ATSigTypeEntry::VariantMember m;
                    m.type_index = type_abs; // temporary absolute offset, remapped later
                    m.name = std::move(name);
                    entry.variant_members.push_back(std::move(m));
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
            case ATSigTag::FUTURE:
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
            case ATSigTag::CLOSURE:
                entry.return_type_index =
                    resolveAbsOffset(entry.return_type_index);
                for (auto& pi : entry.param_type_indices)
                    pi = resolveAbsOffset(pi);
                break;
            case ATSigTag::VARIANT:
                for (auto& m : entry.variant_members) {
                    if (m.type_index != ATSigTypeVariantMemberNoneTypeIndex) {
                        m.type_index = resolveAbsOffset(m.type_index);
                    }
                }
                break;
            default:
                break;
        }
    }

    // Patch decl_table type_offsets (also stored as absolute offsets)
    for (auto& d : out.decl_table) {
        d.type_index = resolveAbsOffset(d.type_index);
    }

    // Remap main_type_off (absolute byte offset) → type-table index.
    out.main_type_index = resolveAbsOffset(out.main_type_index);

    return true;
}

//------------------------------------------------------------------------------
// ATSigWriter implementation
//------------------------------------------------------------------------------

void ATSigWriter::correct_offsets(size_t header_size) {
    for (uint32_t i = 0; i < type_entry_offsets_.size(); ++i) {
        type_entry_offsets_[i] += static_cast<uint32_t>(header_size + decl_data_.size());
    }
}

void ATSigWriter::patch_decl() {
    uint32_t coff = 0;
    while (coff < decl_data_.size()) {
        write_u32(decl_data_, coff, type_entry_offsets_[read_u32(decl_data_.data() + coff)]);
        coff += 4; // Patch offset
        coff += 1; // Skip flag
        uint16_t len = read_u16(decl_data_.data() + coff);
        coff += 2;   // read str len
        coff += len; // skip string
    }
}

void ATSigWriter::patch_types() {
    size_t coff = 0;
    while (coff < type_data_.size()) {
        auto tag = static_cast<ATSigTag>(read_u8(type_data_.data() + coff));
        switch (tag) {
        case ATSigTag::PRIM_VOID:
        case ATSigTag::PRIM_INT:
        case ATSigTag::PRIM_DECIMAL:
        case ATSigTag::PRIM_STRING:
            coff += 1;
            break;

        case ATSigTag::ARRAY:
        case ATSigTag::POINTER:
            write_u32(type_data_, coff + 1,
                      type_entry_offsets_[read_u32(type_data_.data() + coff + 1)]);
            coff += 5;
            break;

        case ATSigTag::FUNC: {
            write_u32(type_data_, coff + 1,
                      type_entry_offsets_[read_u32(type_data_.data() + coff + 1)]);
            coff += 5;
            uint32_t param_count = read_u32(type_data_.data() + coff);
            coff += 4;
            for (uint32_t i = 0; i < param_count; ++i) {
                write_u32(type_data_, coff,
                          type_entry_offsets_[read_u32(type_data_.data() + coff)]);
                coff += 4;
            }
            break;
        }

        case ATSigTag::CLASS: {
            write_u32(type_data_, coff + 1,
                      type_entry_offsets_[read_u32(type_data_.data() + coff + 1)]);
            coff += 5; // constructor_type_off
            uint32_t parent_count = read_u32(type_data_.data() + coff);
            coff += 4;
            for (uint32_t i = 0; i < parent_count; ++i) {
                write_u32(type_data_, coff,
                          type_entry_offsets_[read_u32(type_data_.data() + coff)]);
                coff += 4;
            }
            uint32_t field_count = read_u32(type_data_.data() + coff);
            coff += 4;
            for (uint32_t i = 0; i < field_count; ++i) {
                // ATSigTypeMember: [type_off:4B][field_off:4B][flags:1B][name_len:2B][name...]
                write_u32(type_data_, coff,
                          type_entry_offsets_[read_u32(type_data_.data() + coff)]);
                uint16_t name_len = read_u16(type_data_.data() + coff + 9);
                coff += 11 + name_len;
            }
            break;
        }

        case ATSigTag::TEMPLATE:
        case ATSigTag::INSTANTIATED_TEMPLATE: {
            write_u32(type_data_, coff + 1,
                      type_entry_offsets_[read_u32(type_data_.data() + coff + 1)]);
            coff += 5;
            uint32_t count = read_u32(type_data_.data() + coff);
            coff += 4;
            for (uint32_t i = 0; i < count; ++i) {
                write_u32(type_data_, coff,
                          type_entry_offsets_[read_u32(type_data_.data() + coff)]);
                coff += 4;
            }
            break;
        }

        case ATSigTag::TEMPLATE_PLACEHOLDER: {
            uint32_t constraint_count = read_u32(type_data_.data() + coff + 1);
            coff += 5;
            for (uint32_t i = 0; i < constraint_count; ++i) {
                uint8_t c_tag = read_u8(type_data_.data() + coff);
                if (c_tag == 0) {
                    write_u32(type_data_, coff + 1,
                              type_entry_offsets_[read_u32(type_data_.data() + coff + 1)]);
                    uint16_t name_len = read_u16(type_data_.data() + coff + 5);
                    coff += 7 + name_len;
                } else {
                    write_u32(type_data_, coff + 1,
                              type_entry_offsets_[read_u32(type_data_.data() + coff + 1)]);
                    coff += 5;
                }
            }
            break;
        }

        case ATSigTag::CLOSURE: {
            // [tag:1B][ret_off:4B][num_user_params:2B][user_param_offs:4B*N]
            write_u32(type_data_, coff + 1,
                      type_entry_offsets_[read_u32(type_data_.data() + coff + 1)]);
            coff += 5;
            uint16_t num_user_params = read_u16(type_data_.data() + coff);
            coff += 2;
            for (uint32_t i = 0; i < num_user_params; ++i) {
                write_u32(type_data_, coff,
                          type_entry_offsets_[read_u32(type_data_.data() + coff)]);
                coff += 4;
            }
            break;
        }

        case ATSigTag::FUTURE: {
            // [tag:1B][elem_off:4B]
            write_u32(type_data_, coff + 1,
                      type_entry_offsets_[read_u32(type_data_.data() + coff + 1)]);
            coff += 5;
            break;
        }

        case ATSigTag::VARIANT: {
            // [tag:1B][field_count:4B][member:(type_off:4B,name_len:2B,name:N)*]
            coff += 1; // skip tag
            uint32_t field_count = read_u32(type_data_.data() + coff);
            coff += 4; // skip field_count
            for (uint32_t i = 0; i < field_count; ++i) {
                // member: [type_off:4B][name_len:2B][name:N]
                uint32_t raw_off = read_u32(type_data_.data() + coff);
                if (raw_off != ATSigTypeVariantMemberNoneTypeIndex) {
                    write_u32(type_data_, coff,
                              type_entry_offsets_[raw_off]);
                }
                uint16_t name_len = read_u16(type_data_.data() + coff + 4);
                coff += 6 + name_len;
            }
            break;
        }
        }
    }
}

std::vector<uint8_t> ATSigWriter::finalize(std::string_view main_name_arg,
                                           uint32_t main_type_index_arg) {
    std::string main_name = main_name_arg.empty()
        ? (decl_names_.empty() ? std::string() : decl_names_[0])
        : std::string(main_name_arg);
    // v1 header size: magic(4) + version(2) + decl_length(4) + main_type_off(4) + main_name_len(2) + main_name(N)
    size_t header_size = 4 + 2 + 4 + 4 + 2 + main_name.size();

    correct_offsets(header_size);
    patch_decl();
    patch_types();

    // main_type_index_arg is a type-table INDEX (e.g. 0, 1, 2...).
    // Translate it to an absolute byte offset in the final blob so the
    // reader's resolveAbsOffset() can map it back to a type-table index.
    uint32_t main_type_off = 0;
    if (main_type_index_arg < type_entry_offsets_.size()) {
        main_type_off = type_entry_offsets_[main_type_index_arg];
    }

    // Build header: [magic:4B][version:2B][decl_length:4B][main_type_off:4B][main_name_len:2B][main_name_literal:N]
    std::vector<uint8_t> header;
    header.resize(4 + 2 + 4 + 4 + 2 + main_name.size());
    size_t hpos = 0;
    // magic (ATSIG_MAGIC = 0x47535441u, little-endian: 0x41 0x54 0x53 0x47)
    header[hpos++] = 0x41; header[hpos++] = 0x54; header[hpos++] = 0x53; header[hpos++] = 0x47;
    // version = 1
    header[hpos++] = 1; header[hpos++] = 0;
    // decl_length
    uint32_t decl_length = static_cast<uint32_t>(decl_data_.size());
    header[hpos++] = decl_length & 0xFF; header[hpos++] = (decl_length >> 8) & 0xFF;
    header[hpos++] = (decl_length >> 16) & 0xFF; header[hpos++] = (decl_length >> 24) & 0xFF;
    // main_type_off
    header[hpos++] = main_type_off & 0xFF; header[hpos++] = (main_type_off >> 8) & 0xFF;
    header[hpos++] = (main_type_off >> 16) & 0xFF; header[hpos++] = (main_type_off >> 24) & 0xFF;
    // main_name_len
    header[hpos++] = main_name.size() & 0xFF; header[hpos++] = (main_name.size() >> 8) & 0xFF;
    // main_name_literal
    memcpy(header.data() + hpos, main_name.data(), main_name.size());

    std::vector<uint8_t> out;
    out.reserve(header.size() + decl_data_.size() + type_data_.size());
    out.insert(out.end(), header.begin(), header.end());
    out.insert(out.end(), decl_data_.begin(), decl_data_.end());
    out.insert(out.end(), type_data_.begin(), type_data_.end());
    return out;
}

//------------------------------------------------------------------------------
// ATSigWriter raw byte builders
//------------------------------------------------------------------------------

uint32_t ATSigWriter::addPrimType(std::string_view name, ATSigTag tag) {
    uint32_t idx = static_cast<uint32_t>(names_.size());
    names_.push_back(std::string(name));
    type_entry_offsets_.push_back(static_cast<uint32_t>(type_data_.size()));

    type_data_.push_back(static_cast<uint8_t>(tag));
    return idx;
}

uint32_t ATSigWriter::addFuncType(std::string_view name,
                                   uint32_t returnTypeIdx,
                                   std::span<const uint32_t> paramTypeIdxs) {
    uint32_t idx = static_cast<uint32_t>(names_.size());
    names_.push_back(std::string(name));
    type_entry_offsets_.push_back(static_cast<uint32_t>(type_data_.size()));

    // [tag:1B][ret_off:4B][param_count:4B][param_offs:4B*N]
    type_data_.push_back(static_cast<uint8_t>(ATSigTag::FUNC));
    // ret_off placeholder (will be patched)
    type_data_.push_back(0); type_data_.push_back(0);
    type_data_.push_back(0); type_data_.push_back(0);
    // param_count
    uint32_t paramCount = static_cast<uint32_t>(paramTypeIdxs.size());
    type_data_.push_back(paramCount & 0xFF);
    type_data_.push_back((paramCount >> 8) & 0xFF);
    type_data_.push_back((paramCount >> 16) & 0xFF);
    type_data_.push_back((paramCount >> 24) & 0xFF);
    // param_offs placeholders
    for (uint32_t i = 0; i < paramCount; ++i) {
        type_data_.push_back(0); type_data_.push_back(0);
        type_data_.push_back(0); type_data_.push_back(0);
    }

    // Store the real indices for patching - we use type_entry_offsets_
    // which maps type index -> byte offset in type_data_.
    // But the ret_off and param_offs are stored as absolute offsets in the
    // final blob, not type indices. We need to record them for patching.
    // For now, store them as type indices in type_entry_offsets_ and patch
    // in patch_types() by looking at the raw bytes.
    // Simpler approach: store returnTypeIdx and paramTypeIdxs as type indices,
    // and patch_types will convert them to absolute offsets.

    // We need to track which type indices to patch. Store them in a side table.
    // Actually, patch_types reads the raw bytes and patches u32 values using
    // type_entry_offsets_. So the bytes at ret_off position and param_off
    // positions should contain TYPE INDICES (not absolute offsets), and
    // patch_types will look up type_entry_offsets_[index] to get the absolute
    // offset.
    // But we wrote zeros above. We need to write the type indices instead.

    // Go back and write the type indices
    size_t retOffPos = type_data_.size() - 4 - paramCount * 4 - 8; // back to ret_off
    // Actually let's just rewrite: we know the layout
    // [tag][ret_off:4][param_count:4][params:4*N]
    // We already wrote tag + 4 zeros (ret_off) + param_count + 4*N zeros
    // We need to overwrite the ret_off and param positions with type indices

    // Calculate positions in type_data_
    size_t base = type_entry_offsets_[idx]; // start of this type record
    // ret_off is at base + 1
    // param_count is at base + 5
    // params start at base + 9
    // But we've already appended more data after this record, so we can't
    // easily go back. Let's restructure: write type indices directly.

    // Actually the simplest fix: write the type indices as the raw u32 values
    // at the right positions. Since type_data_ is a vector, we can overwrite.
    // But we already appended zeros. Let's overwrite them.

    // ret_off position
    size_t retPos = base + 1;
    write_u32(type_data_, retPos, returnTypeIdx);

    // param positions
    for (uint32_t i = 0; i < paramCount; ++i) {
        size_t paramPos = base + 9 + i * 4;
        write_u32(type_data_, paramPos, paramTypeIdxs[i]);
    }

    return idx;
}

uint32_t ATSigWriter::addClosureType(std::string_view name,
                                      uint32_t returnTypeIdx,
                                      std::span<const uint32_t> userParamTypeIdxs) {
    uint32_t idx = static_cast<uint32_t>(names_.size());
    names_.push_back(std::string(name));
    type_entry_offsets_.push_back(static_cast<uint32_t>(type_data_.size()));

    // [tag:1B][ret_off:4B][num_user_params:2B][user_param_offs:4B*N]
    type_data_.push_back(static_cast<uint8_t>(ATSigTag::CLOSURE));
    // ret_off placeholder (will be patched)
    type_data_.push_back(0); type_data_.push_back(0);
    type_data_.push_back(0); type_data_.push_back(0);
    // num_user_params (uint16)
    uint32_t numUserParams = static_cast<uint32_t>(userParamTypeIdxs.size());
    type_data_.push_back(numUserParams & 0xFF);
    type_data_.push_back((numUserParams >> 8) & 0xFF);
    // user_param_offs placeholders
    for (uint32_t i = 0; i < numUserParams; ++i) {
        type_data_.push_back(0); type_data_.push_back(0);
        type_data_.push_back(0); type_data_.push_back(0);
    }

    // Write type indices at the right positions for patching
    size_t base = type_entry_offsets_[idx];
    size_t retPos = base + 1;
    write_u32(type_data_, retPos, returnTypeIdx);

    for (uint32_t i = 0; i < numUserParams; ++i) {
        size_t paramPos = base + 7 + i * 4;
        write_u32(type_data_, paramPos, userParamTypeIdxs[i]);
    }

    return idx;
}

uint32_t ATSigWriter::addVariantType(std::string_view name,
                                      uint32_t fieldCount,
                                      std::span<const uint32_t> memberTypeIdxs,
                                      std::span<const std::string> memberNames,
                                      std::span<const uint8_t> memberIsUnit) {
    uint32_t idx = static_cast<uint32_t>(names_.size());
    names_.push_back(std::string(name));
    type_entry_offsets_.push_back(static_cast<uint32_t>(type_data_.size()));

    // [tag:1B][field_count:4B]
    type_data_.push_back(static_cast<uint8_t>(ATSigTag::VARIANT));
    type_data_.push_back(fieldCount & 0xFF);
    type_data_.push_back((fieldCount >> 8) & 0xFF);
    type_data_.push_back((fieldCount >> 16) & 0xFF);
    type_data_.push_back((fieldCount >> 24) & 0xFF);

    // For each member: [type_off:4B][name_len:2B][name:N]
    // Unit members use ATSigTypeVariantMemberNoneTypeIndex sentinel.
    for (uint32_t i = 0; i < fieldCount; ++i) {
        // type_off (4 bytes): use sentinel for unit members
        uint32_t typeIdx = memberIsUnit[i] ? ATSigTypeVariantMemberNoneTypeIndex : memberTypeIdxs[i];
        type_data_.push_back(typeIdx & 0xFF);
        type_data_.push_back((typeIdx >> 8) & 0xFF);
        type_data_.push_back((typeIdx >> 16) & 0xFF);
        type_data_.push_back((typeIdx >> 24) & 0xFF);
        // name_len (2 bytes)
        uint16_t nameLen = static_cast<uint16_t>(memberNames[i].size());
        type_data_.push_back(nameLen & 0xFF);
        type_data_.push_back((nameLen >> 8) & 0xFF);
        // name literal
        for (char c : memberNames[i]) {
            type_data_.push_back(static_cast<uint8_t>(c));
        }
    }

    return idx;
}

uint32_t ATSigWriter::addArrayType(std::string_view name, uint32_t elemTypeIdx) {
    uint32_t idx = static_cast<uint32_t>(names_.size());
    names_.push_back(std::string(name));
    type_entry_offsets_.push_back(static_cast<uint32_t>(type_data_.size()));

    type_data_.push_back(static_cast<uint8_t>(ATSigTag::ARRAY));
    // elem_off placeholder
    type_data_.push_back(0); type_data_.push_back(0);
    type_data_.push_back(0); type_data_.push_back(0);

    size_t base = type_entry_offsets_[idx];
    write_u32(type_data_, base + 1, elemTypeIdx);
    return idx;
}

uint32_t ATSigWriter::addPointerType(std::string_view name, uint32_t elemTypeIdx) {
    uint32_t idx = static_cast<uint32_t>(names_.size());
    names_.push_back(std::string(name));
    type_entry_offsets_.push_back(static_cast<uint32_t>(type_data_.size()));

    type_data_.push_back(static_cast<uint8_t>(ATSigTag::POINTER));
    type_data_.push_back(0); type_data_.push_back(0);
    type_data_.push_back(0); type_data_.push_back(0);

    size_t base = type_entry_offsets_[idx];
    write_u32(type_data_, base + 1, elemTypeIdx);
    return idx;
}

uint32_t ATSigWriter::addFutureType(std::string_view name, uint32_t elemTypeIdx) {
    uint32_t idx = static_cast<uint32_t>(names_.size());
    names_.push_back(std::string(name));
    type_entry_offsets_.push_back(static_cast<uint32_t>(type_data_.size()));

    type_data_.push_back(static_cast<uint8_t>(ATSigTag::FUTURE));
    type_data_.push_back(0); type_data_.push_back(0);
    type_data_.push_back(0); type_data_.push_back(0);

    size_t base = type_entry_offsets_[idx];
    write_u32(type_data_, base + 1, elemTypeIdx);
    return idx;
}

uint32_t ATSigWriter::addClassType(std::string_view name,
                                    uint32_t ctorTypeIdx,
                                    std::span<const uint32_t> parentTypeIdxs,
                                    std::vector<std::tuple<uint32_t, ATSigFlag, std::string>> fields) {
    uint32_t idx = static_cast<uint32_t>(names_.size());
    names_.push_back(std::string(name));
    type_entry_offsets_.push_back(static_cast<uint32_t>(type_data_.size()));

    size_t base = type_entry_offsets_[idx];
    uint32_t parentCount = static_cast<uint32_t>(parentTypeIdxs.size());
    uint32_t fieldCount = static_cast<uint32_t>(fields.size());

    // [tag:1B][ctor_off:4B][parent_count:4B][parents:4B*P]
    type_data_.push_back(static_cast<uint8_t>(ATSigTag::CLASS));
    type_data_.push_back(0); type_data_.push_back(0);
    type_data_.push_back(0); type_data_.push_back(0); // ctor_off placeholder
    type_data_.push_back(parentCount & 0xFF);
    type_data_.push_back((parentCount >> 8) & 0xFF);
    type_data_.push_back((parentCount >> 16) & 0xFF);
    type_data_.push_back((parentCount >> 24) & 0xFF);
    for (uint32_t i = 0; i < parentCount; ++i) {
        type_data_.push_back(0); type_data_.push_back(0);
        type_data_.push_back(0); type_data_.push_back(0); // parent off placeholder
    }

    // [field_count:4B]
    type_data_.push_back(fieldCount & 0xFF);
    type_data_.push_back((fieldCount >> 8) & 0xFF);
    type_data_.push_back((fieldCount >> 16) & 0xFF);
    type_data_.push_back((fieldCount >> 24) & 0xFF);

    // Fields: [type_off:4B][field_off:4B][flags:1B][name_len:2B][name:N]
    for (const auto& [typeIdx, flags, fieldName] : fields) {
        type_data_.push_back(0); type_data_.push_back(0);
        type_data_.push_back(0); type_data_.push_back(0); // type_off placeholder
        type_data_.push_back(0); type_data_.push_back(0);
        type_data_.push_back(0); type_data_.push_back(0); // field_off placeholder (=0)
        type_data_.push_back(static_cast<uint8_t>(flags));
        uint16_t nameLen = static_cast<uint16_t>(fieldName.size());
        type_data_.push_back(nameLen & 0xFF);
        type_data_.push_back((nameLen >> 8) & 0xFF);
        for (char c : fieldName) type_data_.push_back(static_cast<uint8_t>(c));
    }

    // Patch ctor_off and parent offsets
    write_u32(type_data_, base + 1, ctorTypeIdx);
    for (uint32_t i = 0; i < parentCount; ++i) {
        write_u32(type_data_, base + 9 + i * 4, parentTypeIdxs[i]);
    }

    return idx;
}

uint32_t ATSigWriter::addPlaceholderType(std::string_view name,
                                          std::vector<std::tuple<uint8_t, uint32_t, std::string>> constraints) {
    uint32_t idx = static_cast<uint32_t>(names_.size());
    names_.push_back(std::string(name));
    type_entry_offsets_.push_back(static_cast<uint32_t>(type_data_.size()));

    size_t base = type_entry_offsets_[idx];
    uint32_t constraintCount = static_cast<uint32_t>(constraints.size());

    // [tag:1B][constraint_count:4B]
    type_data_.push_back(static_cast<uint8_t>(ATSigTag::TEMPLATE_PLACEHOLDER));
    type_data_.push_back(constraintCount & 0xFF);
    type_data_.push_back((constraintCount >> 8) & 0xFF);
    type_data_.push_back((constraintCount >> 16) & 0xFF);
    type_data_.push_back((constraintCount >> 24) & 0xFF);

    // Constraints
    for (const auto& [cTag, targetIdx, cName] : constraints) {
        type_data_.push_back(cTag);
        if (cTag == 0) {
            // ConstraintMember: [tag:1B][sig_off:4B][name_len:2B][name:N]
            type_data_.push_back(0); type_data_.push_back(0);
            type_data_.push_back(0); type_data_.push_back(0); // sig_off placeholder
            uint16_t nameLen = static_cast<uint16_t>(cName.size());
            type_data_.push_back(nameLen & 0xFF);
            type_data_.push_back((nameLen >> 8) & 0xFF);
            for (char c : cName) type_data_.push_back(static_cast<uint8_t>(c));
        } else {
            // ConstraintTrait: [tag:1B][trait_off:4B]
            type_data_.push_back(0); type_data_.push_back(0);
            type_data_.push_back(0); type_data_.push_back(0); // trait_off placeholder
        }
    }

    // Patch target offsets
    size_t pos = base + 5;
    for (const auto& [cTag, targetIdx, cName] : constraints) {
        write_u32(type_data_, pos + 1, targetIdx); // +1 to skip constraint tag
        if (cTag == 0) {
            pos += 1 + 4 + 2 + cName.size(); // tag + sig_off + name_len + name
        } else {
            pos += 1 + 4; // tag + trait_off
        }
    }

    return idx;
}

uint32_t ATSigWriter::addTemplateType(std::string_view name,
                                       uint32_t templatedTypeIdx,
                                       std::span<const uint32_t> tmplParamTypeIdxs,
                                       std::vector<std::tuple<uint32_t, ATSigFlag, std::string>> fields) {
    uint32_t idx = static_cast<uint32_t>(names_.size());
    names_.push_back(std::string(name));
    type_entry_offsets_.push_back(static_cast<uint32_t>(type_data_.size()));

    size_t base = type_entry_offsets_[idx];
    uint32_t paramCount = static_cast<uint32_t>(tmplParamTypeIdxs.size());
    uint32_t fieldCount = static_cast<uint32_t>(fields.size());

    // [tag:1B][target_off:4B][param_count:4B][param_offs:4B*M]
    type_data_.push_back(static_cast<uint8_t>(ATSigTag::TEMPLATE));
    type_data_.push_back(0); type_data_.push_back(0);
    type_data_.push_back(0); type_data_.push_back(0); // target_off placeholder
    type_data_.push_back(paramCount & 0xFF);
    type_data_.push_back((paramCount >> 8) & 0xFF);
    type_data_.push_back((paramCount >> 16) & 0xFF);
    type_data_.push_back((paramCount >> 24) & 0xFF);
    for (uint32_t i = 0; i < paramCount; ++i) {
        type_data_.push_back(0); type_data_.push_back(0);
        type_data_.push_back(0); type_data_.push_back(0); // param off placeholder
    }

    // [field_count:4B]
    type_data_.push_back(fieldCount & 0xFF);
    type_data_.push_back((fieldCount >> 8) & 0xFF);
    type_data_.push_back((fieldCount >> 16) & 0xFF);
    type_data_.push_back((fieldCount >> 24) & 0xFF);

    // Fields
    for (const auto& [typeIdx, flags, fieldName] : fields) {
        type_data_.push_back(0); type_data_.push_back(0);
        type_data_.push_back(0); type_data_.push_back(0); // type_off placeholder
        type_data_.push_back(static_cast<uint8_t>(flags));
        uint16_t nameLen = static_cast<uint16_t>(fieldName.size());
        type_data_.push_back(nameLen & 0xFF);
        type_data_.push_back((nameLen >> 8) & 0xFF);
        for (char c : fieldName) type_data_.push_back(static_cast<uint8_t>(c));
    }

    // Patch target_off and param offsets
    write_u32(type_data_, base + 1, templatedTypeIdx);
    for (uint32_t i = 0; i < paramCount; ++i) {
        write_u32(type_data_, base + 9 + i * 4, tmplParamTypeIdxs[i]);
    }

    return idx;
}

uint32_t ATSigWriter::addInstantiatedTemplateType(std::string_view name,
                                                   uint32_t templateIdx,
                                                   std::span<const uint32_t> tmplTypeIdxs) {
    uint32_t idx = static_cast<uint32_t>(names_.size());
    names_.push_back(std::string(name));
    type_entry_offsets_.push_back(static_cast<uint32_t>(type_data_.size()));

    size_t base = type_entry_offsets_[idx];
    uint32_t argCount = static_cast<uint32_t>(tmplTypeIdxs.size());

    // [tag:1B][template_off:4B][arg_count:4B][arg_offs:4B*M]
    type_data_.push_back(static_cast<uint8_t>(ATSigTag::INSTANTIATED_TEMPLATE));
    type_data_.push_back(0); type_data_.push_back(0);
    type_data_.push_back(0); type_data_.push_back(0); // template_off placeholder
    type_data_.push_back(argCount & 0xFF);
    type_data_.push_back((argCount >> 8) & 0xFF);
    type_data_.push_back((argCount >> 16) & 0xFF);
    type_data_.push_back((argCount >> 24) & 0xFF);
    for (uint32_t i = 0; i < argCount; ++i) {
        type_data_.push_back(0); type_data_.push_back(0);
        type_data_.push_back(0); type_data_.push_back(0); // arg off placeholder
    }

    // Patch template_off and arg offsets
    write_u32(type_data_, base + 1, templateIdx);
    for (uint32_t i = 0; i < argCount; ++i) {
        write_u32(type_data_, base + 9 + i * 4, tmplTypeIdxs[i]);
    }

    return idx;
}

void ATSigWriter::add_decl(std::string_view name, ATSigFlag flag, uint32_t type_idx) {
    for (uint32_t i = 0; i < decl_names_.size(); ++i) {
        if (decl_names_[i] == name) {
            std::cerr << "sig_handler: duplicate decl name '" << name << "'\n";
            return;
        }
    }
    decl_names_.push_back(std::string(name));

    // Format matches ATSigRegistry::add_decl():
    //   [type_off:4B][flags:1B][name_len:2B][name:N]
    uint32_t typeOff = type_idx;
    decl_data_.push_back(typeOff & 0xFF);
    decl_data_.push_back((typeOff >> 8) & 0xFF);
    decl_data_.push_back((typeOff >> 16) & 0xFF);
    decl_data_.push_back((typeOff >> 24) & 0xFF);
    decl_data_.push_back(static_cast<uint8_t>(flag));
    uint16_t nameLen = static_cast<uint16_t>(name.size());
    decl_data_.push_back(nameLen & 0xFF);
    decl_data_.push_back((nameLen >> 8) & 0xFF);
    for (char c : name) decl_data_.push_back(static_cast<uint8_t>(c));
}

} // namespace at
