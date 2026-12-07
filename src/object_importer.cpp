#include "object_importer.h"

#include "sig_bridge.h"
#include "sig_handler.h"

#include <iostream>
#include <map>
#include <set>
#include <sstream>

namespace at {

ObjectImporter::ObjectImporter() = default;

// Convert an ATSigTypeEntry to a BinSigType (recursive, resolves type
// references within the module).
static BinSigType atsigEntryToBinSigType(const ATSigTypeEntry& entry,
                                          const ATSigModule& module) {
    BinSigType t;
    switch (entry.tag) {
        case ATSigTag::PRIM_VOID:
            t.tag = BinSigType::Prim;
            t.primKind = BinSigType::PVoid;
            break;
        case ATSigTag::PRIM_INT:
            t.tag = BinSigType::Prim;
            t.primKind = BinSigType::PInt;
            break;
        case ATSigTag::PRIM_DECIMAL:
            t.tag = BinSigType::Prim;
            t.primKind = BinSigType::PDecimal;
            break;
        case ATSigTag::PRIM_STRING:
            t.tag = BinSigType::Prim;
            t.primKind = BinSigType::PString;
            break;
        case ATSigTag::ARRAY: {
            t.tag = BinSigType::Array;
            if (entry.target_type_index < module.type_table.size()) {
                t.elementType = std::make_shared<BinSigType>(
                    atsigEntryToBinSigType(module.type_table[entry.target_type_index], module));
            }
            break;
        }
        case ATSigTag::POINTER: {
            t.tag = BinSigType::Ptr;
            if (entry.target_type_index < module.type_table.size()) {
                t.elementType = std::make_shared<BinSigType>(
                    atsigEntryToBinSigType(module.type_table[entry.target_type_index], module));
            }
            break;
        }
        case ATSigTag::FUTURE: {
            t.tag = BinSigType::Future;
            if (entry.target_type_index < module.type_table.size()) {
                t.elementType = std::make_shared<BinSigType>(
                    atsigEntryToBinSigType(module.type_table[entry.target_type_index], module));
            }
            break;
        }
        case ATSigTag::FUNC: {
            t.tag = BinSigType::Func;
            if (entry.return_type_index < module.type_table.size()) {
                t.returnType = std::make_shared<BinSigType>(
                    atsigEntryToBinSigType(module.type_table[entry.return_type_index], module));
            }
            for (uint32_t pi : entry.param_type_indices) {
                if (pi < module.type_table.size()) {
                    t.params.push_back(std::make_shared<BinSigType>(
                        atsigEntryToBinSigType(module.type_table[pi], module)));
                }
            }
            break;
        }
        case ATSigTag::CLOSURE: {
            // Closure: fn_ptr(closure_ptr, user_params...) -> return_type
            // Exported as a Fn with user params only (closure_ptr is implicit)
            t.tag = BinSigType::Func;
            if (entry.return_type_index < module.type_table.size()) {
                t.returnType = std::make_shared<BinSigType>(
                    atsigEntryToBinSigType(module.type_table[entry.return_type_index], module));
            }
            for (uint32_t pi : entry.param_type_indices) {
                if (pi < module.type_table.size()) {
                    t.params.push_back(std::make_shared<BinSigType>(
                        atsigEntryToBinSigType(module.type_table[pi], module)));
                }
            }
            break;
        }
        case ATSigTag::CLASS:
            // Class layout handled separately
            t.tag = BinSigType::Named;
            t.name = entry.fields.empty() ? "class" : entry.fields[0].name;
            break;
        case ATSigTag::TEMPLATE_PLACEHOLDER:
            // Template parameter placeholder — wildcard type that matches anything
            t.tag = BinSigType::Prim;
            t.primKind = BinSigType::PUnknown;
            break;
        case ATSigTag::TEMPLATE:
            // Template declaration type — named type
            t.tag = BinSigType::Named;
            t.name = "template";
            break;
        case ATSigTag::INSTANTIATED_TEMPLATE:
            t.tag = BinSigType::Named;
            t.name = "instantiated";
            break;
        case ATSigTag::VARIANT: {
            t.tag = BinSigType::Variant;
            // Resolve variant members from the imported module's type table.
            for (const auto& m : entry.variant_members) {
                if (m.type_index == ATSigTypeVariantMemberNoneTypeIndex) {
                    // Unit member — no type reference. Use a placeholder type
                    // (PUnknown) so that binSigToType() doesn't dereference null.
                    t.variantMembers.push_back(std::make_shared<BinSigType>(
                        BinSigType::prim(BinSigType::PUnknown)));
                    t.variantMemberNames.push_back(m.name);
                    t.variantMemberIsUnit.push_back(true);
                } else if (m.type_index < module.type_table.size()) {
                    t.variantMembers.push_back(std::make_shared<BinSigType>(
                        atsigEntryToBinSigType(module.type_table[m.type_index], module)));
                    t.variantMemberNames.push_back(m.name);
                    t.variantMemberIsUnit.push_back(false);
                } else {
                    // Dangling reference — use unknown
                    t.variantMembers.push_back(std::make_shared<BinSigType>(
                        BinSigType::prim(BinSigType::PUnknown)));
                    t.variantMemberNames.push_back(m.name);
                    t.variantMemberIsUnit.push_back(false);
                }
            }
            break;
        }
        default:
            t.tag = BinSigType::Named;
            t.name = "unknown";
            break;
    }
    return t;
}

// Convert an ATSigDeclEntry + module into a BinSigDecl.
static BinSigDecl atsigDeclToBinSigDecl(const ATSigDeclEntry& decl,
                                         const ATSigModule& module) {
    BinSigDecl d;
    d.name = decl.name;
    d.flags = static_cast<uint8_t>(decl.flags);

    const ATSigTypeEntry* typeEntry = module.getType(decl.type_index);
    if (!typeEntry) {
        d.kind = BinSigDecl::Fn;
        d.returnType = BinSigType::prim(BinSigType::PVoid);
        return d;
    }

    // Determine kind from type entry tag and flags.
    // ALIAS flag indicates an alias declaration regardless of type tag.
    if (static_cast<uint8_t>(decl.flags) & static_cast<uint8_t>(ATSigFlag::ALIAS)) {
        d.kind = BinSigDecl::Alias;
        // Resolve the alias target type from the type table
        if (decl.type_index < module.type_table.size()) {
            d.aliasTarget = atsigEntryToBinSigType(module.type_table[decl.type_index], module);
        } else {
            d.aliasTarget = BinSigType::prim(BinSigType::PVoid);
        }
        return d;
    }
    switch (typeEntry->tag) {
        case ATSigTag::CLASS:
            d.kind = BinSigDecl::Class;
            break;
        case ATSigTag::TEMPLATE:
            d.kind = BinSigDecl::Meta;
            break;
        case ATSigTag::CLOSURE:
            d.kind = BinSigDecl::Fn;
            d.isClosure = true;
            break;
        default:
            d.kind = BinSigDecl::Fn;
            break;
    }

    // Build function signature from the type entry.
    if (typeEntry->tag == ATSigTag::FUNC) {
        for (uint32_t pi : typeEntry->param_type_indices) {
            if (pi < module.type_table.size()) {
                d.params.push_back({
                    "",
                    std::make_shared<BinSigType>(
                        atsigEntryToBinSigType(module.type_table[pi], module))
                });
            }
        }
        if (typeEntry->return_type_index < module.type_table.size()) {
            d.returnType = atsigEntryToBinSigType(
                module.type_table[typeEntry->return_type_index], module);
        }
    } else if (typeEntry->tag == ATSigTag::CLOSURE) {
        // Closure: user params are the callable args (closure_ptr is implicit first arg)
        for (uint32_t pi : typeEntry->param_type_indices) {
            if (pi < module.type_table.size()) {
                d.params.push_back({
                    "",
                    std::make_shared<BinSigType>(
                        atsigEntryToBinSigType(module.type_table[pi], module))
                });
            }
        }
        if (typeEntry->return_type_index < module.type_table.size()) {
            d.returnType = atsigEntryToBinSigType(
                module.type_table[typeEntry->return_type_index], module);
        }
    } else if (typeEntry->tag == ATSigTag::TEMPLATE) {
        // Template declaration: follow templated_type_off to the FUNC type
        // for function params and return type.
        uint32_t funcTypeIdx = typeEntry->templated_type_index;
        if (funcTypeIdx < module.type_table.size()) {
            const ATSigTypeEntry* funcEntry = module.getType(funcTypeIdx);
            if (funcEntry && funcEntry->tag == ATSigTag::FUNC) {
                for (uint32_t pi : funcEntry->param_type_indices) {
                    if (pi < module.type_table.size()) {
                        d.params.push_back({
                            "",
                            std::make_shared<BinSigType>(
                                atsigEntryToBinSigType(module.type_table[pi], module))
                        });
                    }
                }
                if (funcEntry->return_type_index < module.type_table.size()) {
                    d.returnType = atsigEntryToBinSigType(
                        module.type_table[funcEntry->return_type_index], module);
                }
            }
        }
        // Synthesize template param names: "T0", "T1", ...
        for (uint32_t i = 0; i < typeEntry->tmpl_param_count; ++i) {
            d.templateParams.push_back("T" + std::to_string(i));
        }
    } else {
        // Non-FUNC, non-TEMPLATE types (e.g. CLASS with no specific kind)
        d.returnType = BinSigType::prim(BinSigType::PVoid);
    }

    return d;
}

size_t ObjectImporter::importObjectFile(const std::string& path) {
    if (!reader_.open(path)) return 0;

    importedFuncs_.clear();
    importedObjs_.clear();
    sigs_.clear();

    // Decode .at.sigs: binary "ATSG" format (v1 packed),
    // or legacy one-line-per-function text.
    std::vector<uint8_t> raw = reader_.sectionData(".at.sigs");
    bool sigsParsed = false;

    if (raw.size() >= 6 && raw[0] == 'A' && raw[1] == 'T' &&
        raw[2] == 'S' && raw[3] == 'G') {
        uint16_t version = static_cast<uint16_t>(raw[4]) |
                           (static_cast<uint16_t>(raw[5]) << 8);

        if (version == 1) {
            // v1 packed format (ATSigRegistry / emit_atsig_section / sig_handler).
            // Header: [magic:4B][version:2B][main_type_off:4B][main_name_len:2B][main_name:N]
            // Decl data is empty (ATSigRegistry produces no decl entries);
            // all function info comes from ELF symbols.
            ATSigModule module;
            if (ATSigReader::read(raw, module)) {
                for (const auto& decl : module.decl_table) {
                    sigs_.push_back(atsigDeclToBinSigDecl(decl, module));
                }
                // Use v1 header metadata to expose the module object's CLASS
                // fields as imported symbols. main_type_off → FUNC type → return type → CLASS type.
                if (module.main_type_index < module.type_table.size()) {
                    const ATSigTypeEntry* mainType = module.getType(module.main_type_index);
                    if (mainType && mainType->tag == ATSigTag::FUNC) {
                        if (mainType->return_type_index < module.type_table.size()) {
                            const ATSigTypeEntry* classType = module.getType(mainType->return_type_index);
                            if (classType && classType->tag == ATSigTag::CLASS) {
                                // Derive module name from path for ELF symbol prefixing.
                                size_t slash = path.find_last_of("/\\");
                                std::string modName = (slash != std::string::npos)
                                    ? path.substr(slash + 1) : path;
                                size_t dot = modName.find_last_of('.');
                                if (dot != std::string::npos) modName = modName.substr(0, dot);

                                for (const auto& field : classType->fields) {
                                    if (field.type_index >= module.type_table.size()) continue;
                                    const ATSigTypeEntry* funcType = module.getType(field.type_index);
                                    if (!funcType || funcType->tag != ATSigTag::FUNC) continue;

                                    BinSigDecl d;
                                    d.name = modName + "_" + field.name;
                                    d.kind = BinSigDecl::Fn;
                                    d.flags = static_cast<uint8_t>(field.flags);
                                    for (uint32_t pi : funcType->param_type_indices) {
                                        if (pi < module.type_table.size()) {
                                            d.params.push_back({
                                                "",
                                                std::make_shared<BinSigType>(
                                                    atsigEntryToBinSigType(module.type_table[pi], module))
                                            });
                                        }
                                    }
                                    if (funcType->return_type_index < module.type_table.size()) {
                                        d.returnType = atsigEntryToBinSigType(
                                            module.type_table[funcType->return_type_index], module);
                                    }
                                    sigs_.push_back(std::move(d));
                                }
                            }
                        }
                    }
                }
                sigsParsed = true;
            } else {
                std::cerr << "ObjectImporter: malformed v1 .at.sigs in "
                          << path << "\n";
            }
        } else {
            std::cerr << "ObjectImporter: unsupported .at.sigs version "
                      << version << " in " << path << "\n";
        }
    }

    if (!sigsParsed) {
        // Legacy text format
        for (const auto& line : reader_.signatures()) {
            BinSigDecl d;
            if (parseLegacySigLine(line, d)) sigs_.push_back(std::move(d));
        }
    }

    // ELF symbol name -> signature
    std::map<std::string, const BinSigDecl*> byElfName;
    for (const auto& d : sigs_) byElfName[elfSymbolNameFor(d)] = &d;

    size_t count = 0;
    std::set<const BinSigDecl*> used;
    for (const auto& esym : reader_.symbols()) {
        // Skip undefined symbols (they're references, not definitions)
        if (esym.sectionIndex == SHN_UNDEF) continue;
        // Skip file/local symbols
        if (esym.bind == STB_LOCAL && esym.type != STT_FUNC) continue;
        if (esym.name.empty()) continue;

        Visibility vis = esym.visibility == STV_HIDDEN ? Visibility::Private : Visibility::Public;

        SymbolPtr sym;
        auto sit = byElfName.find(esym.name);
        if (sit != byElfName.end()) {
            // Typed: expose under the language-level name (Foo, not Foo_meta).
            sym = binSigDeclToSymbol(*sit->second);
            used.insert(sit->second);
        } else {
            sym = std::make_shared<Symbol>();
            sym->name = esym.name;
            sym->kind = esym.type == STT_FUNC ? SymbolKind::Function : SymbolKind::Variable;
            sym->type = nullptr; // no signature recorded
        }
        sym->visibility = vis;

        if (insert(sym)) {
            ++count;
            if (esym.type == STT_FUNC) importedFuncs_.push_back(sym->name);
            else importedObjs_.push_back(sym->name);
        }
    }

    // Declarations with no code of their own (classes, aliases) only exist in .at.sigs.
    for (const auto& d : sigs_) {
        if (used.count(&d)) continue;
        if (d.kind != BinSigDecl::Class && d.kind != BinSigDecl::Alias) continue;
        if (insert(binSigDeclToSymbol(d))) {
            ++count;
            importedObjs_.push_back(d.name);
        }
    }

    return count;
}

std::vector<SymbolPtr> ObjectImporter::allSymbols() const {
    std::vector<SymbolPtr> result;
    for (const auto& [name, sym] : locals_) result.push_back(sym);
    return result;
}

std::vector<std::string> ObjectImporter::importedFunctions() const {
    return importedFuncs_;
}

std::vector<std::string> ObjectImporter::importedObjects() const {
    return importedObjs_;
}

bool ObjectImporter::isImported(const std::string& name) const {
    for (const auto& f : importedFuncs_) if (f == name) return true;
    for (const auto& o : importedObjs_) if (o == name) return true;
    return false;
}

} // namespace at
