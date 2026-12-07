#pragma once

#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "../std_modules/at_sigs.h"

namespace at {

// Binary signature data model — used internally by codegen, sig_bridge,
// and object_importer. This is the in-memory representation of signatures,
// independent of any on-disk wire format.
//
// The on-disk wire format is defined in std_modules/at_sigs.h (ATSigHeader,
// ATSigTag, ATSigFlag) and read/written by ATSigReader/ATSigWriter in
// sig_handler.h/cpp.

struct BinSigType {
    enum Tag : uint8_t { Prim=0, Named=1, Func=2, Array=3, Ptr=4, Ref=5, Tmpl=6, Future=7, Variant=8 };
    Tag tag = Prim;
    uint8_t primKind = 0; // see PrimKind below
    std::string name;
    // Class layout (used when tag == Named and it's a class)
    uint32_t size = 0;
    uint32_t alignment = 0;
    uint32_t parent_count = 0;
    std::vector<uint32_t> parent_ids;        // base type indices
    std::vector<uint32_t> parent_offsets;    // byte offset of each parent
    // Fields (uniform: data fields and method fields)
    uint32_t field_count = 0;
    struct Field {
        std::string name;
        std::shared_ptr<BinSigType> type;  // type of the field
        uint32_t offset;
        uint8_t flags; // ATSG_FLAG_CONST, ATSG_FLAG_PUBLIC, ATSG_FLAG_PRIVATE
    };
    std::vector<Field> fields;
    // For Func / Tmpl / Ptr / Ref / Array
    std::vector<std::shared_ptr<BinSigType>> params; // for Func (params) or Tmpl (args)
    std::shared_ptr<BinSigType> returnType; // for Func
    std::shared_ptr<BinSigType> elementType; // for Array, Ptr, Ref
    // For Variant: member types in declaration order; tag index = member position
    std::vector<std::shared_ptr<BinSigType>> variantMembers;
    // For Variant: member names (for cast to .MemberName)
    std::vector<std::string> variantMemberNames;
    // For Variant: true if member is a unit member (no payload)
    std::vector<bool> variantMemberIsUnit;

    enum PrimKind : uint8_t { PInt=0, PDecimal=1, PString=2, PVoid=3, PPtr=4, PUnknown=5 };

    static BinSigType prim(uint8_t k) { BinSigType t; t.tag = Prim; t.primKind = k; return t; }
    static BinSigType named(const std::string& n) { BinSigType t; t.tag = Named; t.name = n; return t; }
    static BinSigType wrap(Tag tag, const BinSigType& elem) {
        BinSigType t; t.tag = tag; t.elementType = std::make_shared<BinSigType>(elem); return t;
    }
};

struct BinSigDecl {
    enum Kind : uint8_t { Fn=0, Class=1, Alias=2, Meta=3 };
    Kind kind = Fn;
    std::string name;
    std::vector<std::string> templateParams;
    uint8_t flags = 0; // ATSG_FLAG_CONST, ATSG_FLAG_PUBLIC, ATSG_FLAG_PRIVATE
    // For Fn/Meta:
    std::vector<std::pair<std::string, std::shared_ptr<BinSigType>>> params; // (name, type)
    BinSigType returnType;
    bool isClosure = false; // true if this is a closure (call via closure_ptr first arg)
    // For Class:
    uint16_t typeIdx = 0; // index into type table for layout
    // For Alias:
    BinSigType aliasTarget;
};

} // namespace at
