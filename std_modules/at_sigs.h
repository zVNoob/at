#ifndef ATSG_SIGS_H
#define ATSG_SIGS_H

#include <array>
#include <bit>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

// Byte-level little-endian wrapper to keep wire layout consistent across
// architectures and safe during constexpr evaluation.
template <typename T> struct le_val;

// Integer path (uint16_t, uint32_t, int32_t...)
template <std::integral T> struct __attribute__((packed)) le_val<T> {
  uint8_t bytes[sizeof(T)]{};

  constexpr le_val() = default;
  constexpr le_val(T val) noexcept {
    using U = std::make_unsigned_t<T>;
    U uval = static_cast<U>(val);
    for (size_t i = 0; i < sizeof(T); ++i) {
      bytes[i] = static_cast<uint8_t>((uval >> (i * 8)) & 0xFF);
    }
  }

  // Deserialize little-endian bytes back into T.
  constexpr operator T() const noexcept {
    using U = std::make_unsigned_t<T>;
    U uval = 0;
    for (size_t i = 0; i < sizeof(T); ++i) {
      uval |= static_cast<U>(bytes[i]) << (i * 8);
    }
    return static_cast<T>(uval);
  }
};

// Enum Class path (ATSigTag, ATSigFlag...)
template <typename T>
  requires std::is_enum_v<T>
struct le_val<T> : le_val<std::underlying_type_t<T>> {
  using Base = le_val<std::underlying_type_t<T>>;
  using Base::Base;

  constexpr le_val(T val) noexcept
      : Base(static_cast<std::underlying_type_t<T>>(val)) {}

  constexpr operator T() const noexcept {
    return static_cast<T>(static_cast<std::underlying_type_t<T>>(*this));
  }
};


// Kind tags for type entries stored in type_data.
enum class ATSigTag : uint8_t {
  PRIM_VOID = 0u,
  PRIM_INT,
  PRIM_DECIMAL,
  PRIM_STRING,
  FUNC,
  CLOSURE,
  FUTURE,
  ARRAY,
  POINTER,
  CLASS,
  VARIANT,
  TEMPLATE_PLACEHOLDER,
  TEMPLATE,
  INSTANTIATED_TEMPLATE
};

// Visibility and modifier flags for declarations and class members.
enum class ATSigFlag : uint8_t {
  PUBLIC = 0u,
  CONST = 1u,
  PROTECTED = 2u,
  PRIVATE = 4u,
  ALIAS = 8u,
};

// Backward-compatible macros for old code referencing ATSG_FLAG_*.
#define ATSG_FLAG_PUBLIC static_cast<uint8_t>(ATSigFlag::PUBLIC)
#define ATSG_FLAG_CONST static_cast<uint8_t>(ATSigFlag::CONST)
#define ATSG_FLAG_PROTECTED static_cast<uint8_t>(ATSigFlag::PROTECTED)
#define ATSG_FLAG_PRIVATE static_cast<uint8_t>(ATSigFlag::PRIVATE)

using le_u16 = le_val<uint16_t>;
using le_u32 = le_val<uint32_t>;

// Little-endian "ATSG" magic header and signature format version.
constexpr le_u32 ATSIG_MAGIC = 0x47535441u;
constexpr le_u16 ATSIG_VERSION = 1u;

// Section header preceding decl_data and type_data:
// [magic: 4B] [version: 2B] [decl_length: 4B] [main_type_off: 4B]
// [main_name_len: 2B] [main_name_literal: N bytes].
template<uint32_t N>
struct __attribute__((packed, aligned(1))) ATSigHeader {
  le_u32 magic = ATSIG_MAGIC;
  le_u16 version = ATSIG_VERSION;
  le_u32 decl_length = 0;
  le_u32 main_type_off;
  le_u16 main_name_len = N;
  uint8_t main_name_literal[N];
  // Copies N characters from a null-terminated string literal of size N + 1.
  constexpr ATSigHeader(const char (&name)[N + 1], uint32_t type_off,
                        uint32_t decl_len) {
    this->magic = ATSIG_MAGIC;
    this->version = ATSIG_VERSION;
    this->decl_length = static_cast<le_u32>(decl_len);
    this->main_type_off = type_off;
    this->main_name_len = static_cast<le_u16>(N);
    for (uint32_t i = 0; i < N; ++i) {
      this->main_name_literal[i] = static_cast<uint8_t>(name[i]);
    }
  }
};

// Deduction guide stripping the trailing null terminator from string literals.
template <uint32_t M>
ATSigHeader(const char (&)[M], uint32_t, uint32_t)
    -> ATSigHeader<M - 1>;


// Base type header containing only the entry tag.
struct __attribute__((packed, aligned(1))) ATSigType {
  ATSigTag tag;
};

struct __attribute__((packed, aligned(1))) ATSigTypePrim {
  ATSigTag tag;
};

constexpr ATSigTypePrim at_type_prim(ATSigTag tag) noexcept {
  return ATSigTypePrim{tag};
}

// Function type: [tag: 1B] [return_type_off: 4B] [param_count: 4B] [param_type_off[N]: 4B * N].
// Type indices are stored during construction and patched to byte offsets in finalize().
template <uint32_t N> struct __attribute__((packed, aligned(1))) ATSigTypeFunc {
  ATSigTag tag = ATSigTag::FUNC;
  le_u32 return_type_off;
  le_u32 param_count = N;
  le_u32 param_type_off[N];
};

template <std::convertible_to<uint32_t>... Indices>
constexpr auto at_type_func(uint32_t return_type_idx,
                            Indices... param_type_idx) {
  constexpr uint32_t N = static_cast<uint32_t>(sizeof...(Indices));
  return ATSigTypeFunc<N>{
      .tag = ATSigTag::FUNC,
      .return_type_off = return_type_idx,
      .param_count = N,
      .param_type_off = {static_cast<uint32_t>(param_type_idx)...}};
}

// Closure type: [tag: 1B] [return_type_off: 4B] [param_count: 4B] [param_type_off[N]: 4B * N].
// Type indices are stored during construction and patched to byte offsets in finalize().
template <uint32_t N> struct __attribute__((packed, aligned(1))) ATSigTypeClosure {
  ATSigTag tag = ATSigTag::CLOSURE;
  le_u32 return_type_off;
  le_u32 param_count = N;
  le_u32 param_type_off[N];
};

template <std::convertible_to<uint32_t>... Indices>
constexpr auto at_type_closure(uint32_t return_type_idx,
                            Indices... param_type_idx) {
  constexpr uint32_t N = static_cast<uint32_t>(sizeof...(Indices));
  return ATSigTypeClosure<N>{
      .tag = ATSigTag::CLOSURE,
      .return_type_off = return_type_idx,
      .param_count = N,
      .param_type_off = {static_cast<uint32_t>(param_type_idx)...}};
}

// Array type: [tag: 1B] [member_type_off: 4B].
struct __attribute__((packed, aligned(1))) ATSigTypeArray {
  ATSigTag tag = ATSigTag::ARRAY;
  le_u32 member_type_off;
};

constexpr auto at_type_array(uint32_t member_type_idx) noexcept {
  return ATSigTypeArray{ATSigTag::ARRAY, member_type_idx};
}

struct __attribute__((packed, aligned(1))) ATSigTypePointer {
  ATSigTag tag = ATSigTag::POINTER;
  le_u32 underlying_type_off;
};

constexpr ATSigTypePointer
at_type_pointer(uint32_t underlying_type_idx) noexcept {
  return ATSigTypePointer{ATSigTag::POINTER, underlying_type_idx};
}

// Future type: [tag: 1B] [elem_type_off: 4B].
// Like POINTER, a future handle wraps an element type.
struct __attribute__((packed, aligned(1))) ATSigTypeFuture {
  ATSigTag tag = ATSigTag::FUTURE;
  le_u32 elem_type_off;
};

constexpr ATSigTypeFuture
at_type_future(uint32_t elem_type_idx) noexcept {
  return ATSigTypeFuture{ATSigTag::FUTURE, elem_type_idx};
}

constexpr ATSigFlag operator|(ATSigFlag a, ATSigFlag b) noexcept {
  return static_cast<ATSigFlag>(static_cast<uint16_t>(a) |
                                static_cast<uint16_t>(b));
}

// Class member descriptor:
// [type_off: 4B] [flags: 1B] [name_len: 2B] [name_literal: N bytes].
template <uint32_t N>
struct __attribute__((packed, aligned(1))) ATSigTypeMember {
  le_u32 type_off;
  le_u32 field_off;
  ATSigFlag flags;
  le_u16 name_len = N;
  uint8_t name_literal[N];

  // Copies N characters from a null-terminated string literal of size N + 1.
  constexpr ATSigTypeMember(uint32_t field_offset, uint32_t type_idx, ATSigFlag flags,
                            const char (&name)[N + 1]) {
    this->field_off = field_offset;
    this->type_off = type_idx;
    this->flags = flags;
    this->name_len = static_cast<le_u16>(N);
    for (uint32_t i = 0; i < N; ++i) {
      this->name_literal[i] = static_cast<uint8_t>(name[i]);
    }
  }
};

// Deduction guide stripping the trailing null terminator from string literals.
template <uint32_t M>
ATSigTypeMember(uint32_t, uint32_t, ATSigFlag, const char (&)[M])
    -> ATSigTypeMember<M - 1>;

// Class type:
// [tag: 1B] [constructor_type_off: 4B] [parent_count: 4B] [parent_type_off[ParentCount]: 4B * ParentCount]
// [field_count: 4B] [fields_data: MembersBytes].
template <uint32_t ParentCount, uint32_t FieldCount, uint32_t MembersBytes>
struct __attribute__((packed, aligned(1))) ATSigTypeClass {
  ATSigTag tag = ATSigTag::CLASS;
  le_u32 constructor_type_off;
  le_u32 parent_count = ParentCount;
  le_u32 parent_type_off[ParentCount];
  le_u32 field_count = FieldCount;
  uint8_t fields_data[MembersBytes];
};

template <typename T>
constexpr std::array<uint8_t, sizeof(T)> type_to_bytes(const T &obj) {
  return std::bit_cast<std::array<uint8_t, sizeof(T)>>(obj);
}

template <std::size_t ParentCount, uint32_t... MemberLens>
constexpr auto at_type_class(uint32_t ctor_type_idx,
                             std::span<const uint32_t, ParentCount> parent_idx,
                             ATSigTypeMember<MemberLens>... members) noexcept {
  constexpr uint32_t FieldCount = sizeof...(MemberLens);
  constexpr uint32_t MembersBytes =
      (sizeof(ATSigTypeMember<MemberLens>) + ... + 0);
  ATSigTypeClass<static_cast<uint32_t>(ParentCount), FieldCount, MembersBytes>
      out{.tag = ATSigTag::CLASS,
          .constructor_type_off = ctor_type_idx,
          .parent_count = static_cast<uint32_t>(ParentCount),
          .parent_type_off = {},
          .field_count = FieldCount,
          .fields_data = {}};

  // Copy parent indices element by element
  for (std::size_t i = 0; i < ParentCount; ++i) {
    out.parent_type_off[i] = parent_idx[i];
  }
  // Append each member's byte representation sequentially into fields_data.
  uint32_t cursor = 0;
  auto append_member = [&cursor, &out](const auto &m) {
    auto bytes = type_to_bytes(m);
    for (uint32_t i = 0; i < sizeof(m); ++i) {
      out.fields_data[cursor + i] = bytes[i];
    }
    cursor += sizeof(m);
  };
  (append_member(members), ...);
  return out;
}

template <std::size_t ParentCount, uint32_t... MemberLens>
constexpr auto at_type_class(uint32_t ctor_type_idx,
                             const uint32_t (&parent_idx)[ParentCount],
                             ATSigTypeMember<MemberLens>... members) noexcept {
  return at_type_class(ctor_type_idx,
                       std::span<const uint32_t, ParentCount>(parent_idx),
                       members...);
}

// 3. Zero-parent overload (e.g., at_type_class(5, m_x, m_y))
template <uint32_t... MemberLens>
constexpr auto at_type_class(uint32_t ctor_type_idx,
                             ATSigTypeMember<MemberLens>... members) noexcept {
  return at_type_class(ctor_type_idx, std::span<const uint32_t, 0>{},
                       members...);
}

// Variant member descriptor:
// [type_off: 4B] [name_len: 2B] [name_literal: N bytes].
constexpr uint32_t ATSigTypeVariantMemberNoneTypeIndex = UINT32_MAX;
template <uint32_t N>
struct __attribute__((packed, aligned(1))) ATSigTypeVariantMember {
  le_u32 type_off = ATSigTypeVariantMemberNoneTypeIndex;
  le_u16 name_len = N;
  uint8_t name_literal[N];

  // Copies N characters from a null-terminated string literal of size N + 1.
  constexpr ATSigTypeVariantMember(uint32_t type_idx,
                            const char (&name)[N + 1]) {
    this->type_off = type_idx;
    this->name_len = static_cast<le_u16>(N);
    for (uint32_t i = 0; i < N; ++i) {
      this->name_literal[i] = static_cast<uint8_t>(name[i]);
    }
  }
};

// Deduction guide stripping the trailing null terminator from string literals.
template <uint32_t M>
ATSigTypeVariantMember(uint32_t, const char (&)[M])
    -> ATSigTypeVariantMember<M - 1>;

// Class type:
// [tag: 1B] [field_count: 4B] [fields_data: MembersBytes].
template <uint32_t MemberCount, uint32_t MembersBytes>
struct __attribute__((packed, aligned(1))) ATSigTypeVariant {
  ATSigTag tag = ATSigTag::VARIANT;
  le_u32 member_count = MemberCount;
  uint8_t members_data[MembersBytes];
};

template <uint32_t... MemberLens>
constexpr auto at_type_variant(ATSigTypeVariantMember<MemberLens>... members) noexcept {
  constexpr uint32_t FieldCount = sizeof...(MemberLens);
  constexpr uint32_t MembersBytes =
      (sizeof(ATSigTypeVariantMember<MemberLens>) + ... + 0);
  ATSigTypeVariant<FieldCount, MembersBytes>
      out{.tag = ATSigTag::VARIANT,
          .field_count = FieldCount,
          .fields_data = {}};

  // Append each member's byte representation sequentially into fields_data.
  uint32_t cursor = 0;
  auto append_member = [&cursor, &out](const auto &m) {
    auto bytes = type_to_bytes(m);
    for (uint32_t i = 0; i < sizeof(m); ++i) {
      out.fields_data[cursor + i] = bytes[i];
    }
    cursor += sizeof(m);
  };
  (append_member(members), ...);
  return out;
}


/// --- Wire-format structs for template types ---
// Format definitions only; no builder API is exposed to external modules due to
// template signature complexity.

template <uint32_t N>
struct __attribute__((packed, aligned(1))) ATSigTypeConstraintMember {
  uint8_t tag = 0;
  le_u32 sig_off; // be function type if a method, normal if a field
  le_u16 name_len = N;
  uint8_t name_literal[N]; // Can be +,-, ... to represent operator, empty to
                           // represent constructor
};

template <uint32_t N>
struct __attribute__((packed, aligned(1))) ATSigTypeConstraintTrait {
  uint8_t tag = 1;
  le_u32 trait_off;
};

template <uint32_t ConstraintBytesTotal>
struct __attribute__((packed, aligned(1))) ATSigTypeTemplatePlaceholder {
  ATSigTag tag = ATSigTag::TEMPLATE_PLACEHOLDER;
  le_u32 constraint_count;
  uint8_t constraint_bytes[ConstraintBytesTotal];
};

template <uint32_t M, uint32_t N>
struct __attribute__((packed, aligned(1))) ATSigTypeTemplate {
  ATSigTag tag = ATSigTag::TEMPLATE;
  le_u32 templated_type_off;
  le_u32 tmpl_param_count = M;
  le_u32 tmpl_param_off[M];
  le_u16 name_len = N;
  uint8_t name_literal[N];
};

template <uint32_t M>
struct __attribute__((packed, aligned(1))) ATSigTypeInstantiatedTemplate {
  ATSigTag tag = ATSigTag::INSTANTIATED_TEMPLATE;
  le_u32 template_off;
  le_u32 tmpl_type_count = M;
  le_u32 tmpl_type_off[M];
};



// Compile-time registry that collects type and declaration entries using
// temporary type indices, then resolves them to byte offsets in finalize().
class ATSigRegistry {
  std::vector<std::string_view> type_name{};
  std::vector<uint32_t> type_name_index{};
  std::vector<std::vector<uint8_t>> type_data{};


  static constexpr uint8_t read_u8(std::span<uint8_t> blob, size_t offset) {
    return blob[offset];
  }
  static constexpr uint32_t read_u16(std::span<const uint8_t> blob,
                                     size_t offset) {
    return static_cast<uint32_t>(blob[offset]) |
           (static_cast<uint32_t>(blob[offset + 1]) << 8);
  }
  static constexpr uint32_t read_u32(std::span<const uint8_t> blob,
                                     size_t offset) {
    return static_cast<uint32_t>(blob[offset]) |
           (static_cast<uint32_t>(blob[offset + 1]) << 8) |
           (static_cast<uint32_t>(blob[offset + 2]) << 16) |
           (static_cast<uint32_t>(blob[offset + 3]) << 24);
  }
  static constexpr void write_u32(std::span<uint8_t> blob, size_t offset,
                                  uint32_t val) {
    blob[offset] = static_cast<uint8_t>(val & 0xFF);
    blob[offset + 1] = static_cast<uint8_t>((val >> 8) & 0xFF);
    blob[offset + 2] = static_cast<uint8_t>((val >> 16) & 0xFF);
    blob[offset + 3] = static_cast<uint8_t>((val >> 24) & 0xFF);
  }

  static constexpr void patch_offset(std::span<uint8_t> blob, std::span<uint32_t> ref_table, size_t offset) {
    write_u32(blob, offset, ref_table[read_u32(blob, offset)]);
  }

  template <typename T>
  constexpr uint32_t insert_type(const T &type_obj) { 
    auto bytes = type_to_bytes(type_obj);
    for (uint32_t i = 0;i < type_data.size(); ++i) {
      if (type_data[i].size() != bytes.size()) continue;
      bool ok = true;
      for (uint32_t j = 0;j < bytes.size(); ++j) 
        if (type_data[i][j] != bytes[j]) {
          ok = false;
          continue;
        }
      if (ok) return i;
    }
    type_data.push_back(std::vector<uint8_t>(bytes.begin(), bytes.end()));
    return type_data.size() - 1;
  }

public:
  constexpr ATSigRegistry() = default;

  // Register a named type entry (empty string "" marks an anonymous type and
  // bypasses duplicate name checks). Returns the type index for later references.
  template <typename T>
  constexpr uint32_t add_type(std::string_view name, const T &type_obj) {
    if (name.size()) {
      for (uint32_t i = 0; i < type_name.size(); ++i) {
        if (type_name[i] == name) {
          throw "Duplicate name"; // This will show up as error when there are
                                // actual error in de`claration
        }
      }
      type_name.push_back(name);
      type_name_index.push_back(insert_type(type_obj));
      return type_name_index.back();
   } else return insert_type(type_obj);
  }
  
  // Shorthand overload for registering an anonymous type entry.
  template <typename T>
  constexpr uint32_t add_type(const T &type_obj) {
    return add_type("", type_obj);
  }
  
  // Look up a previously registered named type index.
  constexpr uint32_t idx(std::string_view name) const {
    if (name == "")
      throw "Cannot query unnamed type";
    for (uint32_t i = 0; i < type_name.size(); ++i) {
      if (type_name[i] == name)
        return type_name_index[i];
    }
    throw "Type not found"; // This will show up as error when there are actual
                            // error in declaration
  }
  
  // Patch all offsets and assemble [ATSigHeader][decl_data][type_data]
  template<uint32_t N>
  constexpr auto finalize(const char (&main_symbol_name)[N], uint32_t main_type,
                          uint32_t decl_len) {
    auto header = type_to_bytes(ATSigHeader{main_symbol_name, main_type, decl_len});
    // Prepare offset
    std::vector<uint32_t> offset{};
    offset.push_back(header.size());
    for (int i = 1;i < type_data.size(); ++i) 
      offset.push_back(offset[i-1] + type_data[i-1].size());
    // Patch header main_type_off (at offset 10: magic4+version2+decl_length4)
    patch_offset(header, offset, 10);
    // Patch type data offset
    for (auto& d: type_data) {
      int n = 0;
      if (d.size() > 5) n = read_u32(d, 5);
      switch (static_cast<ATSigTag>(read_u8(d, 0))) {
        case ATSigTag::CLASS: {
          uint32_t m = read_u32(d, 9 + n * 4);
          uint32_t cursor = 13 + n * 4;
          for (int i = 0;i < m; ++i) {
            patch_offset(d, offset, cursor);
            uint32_t name_len = read_u16(d, cursor + 9);
            cursor += 11 + name_len;
          }
        }
        case ATSigTag::CLOSURE:
        case ATSigTag::FUNC: {
          for (int i = 0;i < n; ++i) {
            patch_offset(d, offset, 9 + i * 4);
          }
        }
        case ATSigTag::ARRAY:
        case ATSigTag::POINTER:
        case ATSigTag::FUTURE:
          patch_offset(d, offset, 1);
          break;
        case ATSigTag::VARIANT: {
          n = read_u32(d, 1);
          uint32_t cursor = 5;
          for (int i = 0;i < n; ++i) {
            uint32_t tmp = read_u32(d, cursor);
            if (tmp != ATSigTypeVariantMemberNoneTypeIndex)
              patch_offset(d, offset, cursor);
            uint32_t name_len = read_u16(d, cursor + 4);
            cursor += 6 + name_len;
          }
          break;
        }
        default:break;
      }
    }
    // Craft final blob (as vector)
    std::vector<uint8_t> out{};
    out.insert(out.end(), header.begin(), header.end());
    for (auto d: type_data)
      out.insert(out.end(), d.begin(), d.end());
    return out;
  }
};


// Materializes a transient std::vector<uint8_t> produced by `Fn{}` into a
// fixed-size std::array<uint8_t, N> inside `consteval` so no heap allocation
// escapes constant evaluation.
// Usage:
// __attribute__((section(".at.sigs"), used))
// auto sigs_section = emit_atsig_section([](){
//   ATSigRegistry reg;
//   ...
//   return reg.finalize("<modname>_main", 
//     reg.add_type(
//       at_type_func(
//         at_type_class(...)
//       )
//     )
//   );
// });
template <typename Fn> consteval auto emit_atsig_section(Fn) {
  // 1. Call Fn{}() inside a constant expression ONLY to extract .size() (an
  // integer!)
  constexpr std::size_t N = Fn{}().size();

  // 2. Plain `auto` (NOT `constexpr`) keeps the std::vector transient inside
  // consteval
  auto vec = Fn{}();

  // 3. Mutable local std::array inside consteval (becomes constexpr when
  // returned!)
  std::array<uint8_t, N> out{};
  for (std::size_t i = 0; i < N; ++i) {
    out[i] = vec[i];
  }
  return out; // vec is destroyed here; out is returned as a compile-time array!
}

#define ATSIG_SECTION __attribute__((section(".at.sigs"),used))

#endif // ATSG_SIGS_H

