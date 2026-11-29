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
  ARRAY,
  POINTER,
  CLASS,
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
constexpr le_u16 ATSIG_VERSION = 5u;

// Section header preceding decl_data and type_data:
// [magic: 4B] [version: 2B] [decl_length: 4B]
struct __attribute__((packed, aligned(1))) ATSigHeader {
  le_u32 magic = ATSIG_MAGIC;
  le_u16 version = ATSIG_VERSION;
  le_u32 decl_length;
};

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

constexpr ATSigFlag operator|(ATSigFlag a, ATSigFlag b) noexcept {
  return static_cast<ATSigFlag>(static_cast<uint16_t>(a) |
                                static_cast<uint16_t>(b));
}

// Class member descriptor:
// [type_off: 4B] [flags: 1B] [name_len: 2B] [name_literal: N bytes].
template <uint32_t N>
struct __attribute__((packed, aligned(1))) ATSigTypeMember {
  le_u32 type_off;
  ATSigFlag flags;
  le_u16 name_len = N;
  uint8_t name_literal[N];

  // Copies N characters from a null-terminated string literal of size N + 1.
  constexpr ATSigTypeMember(uint32_t type_idx, ATSigFlag flags,
                            const char (&name)[N + 1]) {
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
ATSigTypeMember(uint32_t, ATSigFlag, const char (&)[M])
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

template <uint32_t M>
struct __attribute__((packed, aligned(1))) ATSigTypeTemplate {
  ATSigTag tag = ATSigTag::TEMPLATE;
  le_u32 templated_type_off;
  le_u32 tmpl_param_count = M;
  le_u32 tmpl_param_off[M];
};

template <uint32_t M>
struct __attribute__((packed, aligned(1))) ATSigTypeInstantiatedTemplate {
  ATSigTag tag = ATSigTag::INSTANTIATED_TEMPLATE;
  le_u32 template_off;
  le_u32 tmpl_type_count = M;
  le_u32 tmpl_type_off[M];
};

// Exported symbol declaration record placed in decl_data:
// [type_off: 4B] [flags: 1B] [name_len: 2B] [name_literal: N bytes].
template <uint32_t N> struct __attribute__((packed, aligned(1))) ATSigDecl {
  le_u32 type_off;
  ATSigFlag flags;
  le_u16 name_len = N;
  uint8_t name_literal[N];

  constexpr ATSigDecl(uint32_t type_idx, ATSigFlag flags,
                      const char (&name)[N + 1]) {
    this->type_off = type_idx;
    this->flags = flags;
    this->name_len = static_cast<le_u16>(N);
    for (uint32_t i = 0; i < N; ++i) {
      this->name_literal[i] = static_cast<uint8_t>(name[i]);
    }
  }
};

template <uint32_t M>
ATSigDecl(uint32_t, ATSigFlag, const char (&)[M]) -> ATSigDecl<M - 1>;

// Compile-time registry that collects type and declaration entries using
// temporary type indices, then resolves them to byte offsets in finalize().
class ATSigRegistry {
  std::vector<std::string_view> names{};
  std::vector<uint8_t> type_data{};
  std::vector<uint8_t> decl_data{};
  std::vector<uint32_t> type_entry_offsets{};
  std::vector<std::string_view> decl_names{};
  constexpr void correct_offsets() {
    for (uint32_t i = 0; i < type_entry_offsets.size(); ++i) {
      type_entry_offsets[i] += sizeof(ATSigHeader) + decl_data.size();
    }
  }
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
  constexpr void patch_u32(std::span<uint8_t> blob, size_t offset) {
    write_u32(blob, offset, type_entry_offsets[read_u32(blob, offset)]);
  }
  constexpr void patch_decl() {
    uint32_t coff = 0;
    while (coff < decl_data.size()) {
      patch_u32(decl_data, coff);
      coff += 4; // Patch offset
      coff += 1; // Skip flag
      uint16_t len = read_u16(decl_data, coff);
      coff += 2;   // read str len
      coff += len; // skip string
    }
  }
  constexpr void patch_types() {
    size_t coff = 0;
    while (coff < type_data.size()) {
      auto tag = static_cast<ATSigTag>(read_u8(type_data, coff));
      switch (tag) {
      case ATSigTag::PRIM_VOID:
      case ATSigTag::PRIM_INT:
      case ATSigTag::PRIM_DECIMAL:
      case ATSigTag::PRIM_STRING:
        // [tag:1B]
        coff += 1;
        break;

      case ATSigTag::ARRAY:
      case ATSigTag::POINTER:
        // [tag: 1B] [underlying_off: 4B]
        patch_u32(type_data, coff + 1);
        coff += 5;
        break;

      case ATSigTag::FUNC: {
        // [tag: 1B] [ret_off: 4B] [param_count: 4B] [params: 4B * N]
        patch_u32(type_data, coff + 1);
        coff += 5;
        uint32_t param_count = read_u32(type_data, coff);
        coff += 4;
        for (uint32_t i = 0; i < param_count; ++i) {
          patch_u32(type_data, coff);
          coff += 4;
        }
        break;
      }

      case ATSigTag::CLASS: {
        // [tag: 1B] [ctor_off: 4B] [parent_count: 4B] [parents...]
        // [field_count: 4B] [members...]
        patch_u32(type_data, coff + 1);
        coff += 5; // constructor_type_off
        uint32_t parent_count = read_u32(type_data, coff);
        coff += 4;
        for (uint32_t i = 0; i < parent_count; ++i) {
          patch_u32(type_data, coff);
          coff += 4;
        }
        uint32_t field_count = read_u32(type_data, coff);
        coff += 4;
        for (uint32_t i = 0; i < field_count; ++i) {
          // ATSigTypeMember: [type_off: 4B] [flags: 1B] [name_len: 2B]
          // [name...]
          patch_u32(type_data, coff);
          uint16_t name_len = read_u16(type_data, coff + 5);
          coff += 7 + name_len;
        }
        break;
      }

      case ATSigTag::TEMPLATE:
      case ATSigTag::INSTANTIATED_TEMPLATE: {
        // [tag: 1B] [target_off: 4B] [count: 4B] [args: 4B * M]
        patch_u32(type_data, coff + 1);
        coff += 5;
        uint32_t count = read_u32(type_data, coff);
        coff += 4;
        for (uint32_t i = 0; i < count; ++i) {
          patch_u32(type_data, coff);
          coff += 4;
        }
        break;
      }

      case ATSigTag::TEMPLATE_PLACEHOLDER: {
        uint32_t constraint_count = read_u32(type_data, coff + 1);
        coff += 5;
        for (uint32_t i = 0; i < constraint_count; ++i) {
          uint8_t c_tag = read_u8(type_data, coff);
          if (c_tag == 0) { // ConstraintMember: [tag: 1B] [sig_off: 4B]
                            // [name_len: 2B] [name...]
            patch_u32(type_data, coff + 1);
            uint16_t name_len = read_u16(type_data, coff + 5);
            coff += 7 + name_len;
          } else { // ConstraintTrait: [tag: 1B] [trait_off: 4B]
            patch_u32(type_data, coff + 1);
            coff += 5;
          }
        }
        break;
      }
      }
    }
  }

public:
  constexpr ATSigRegistry() = default;

  // Register a named type entry (empty string "" marks an anonymous type and
  // bypasses duplicate name checks). Returns the type index for later references.
  template <typename T>
  constexpr uint32_t add_type(std::string_view name, const T &type_obj) {
    for (uint32_t i = 0; i < names.size(); ++i) {
      if (names[i] == "")
        continue;
      if (names[i] == name) {
        throw "Duplicate name"; // This will show up as error when there are
                                // actual error in declaration
      }
    }
    names.push_back(name);
    type_entry_offsets.push_back(static_cast<uint32_t>(type_data.size()));

    auto bytes = type_to_bytes(type_obj);
    for (uint32_t i = 0; i < sizeof(T); ++i) {
      type_data.push_back(bytes[i]);
    }
    return names.size() - 1;
  }
  
  // Shorthand overload for registering an anonymous type entry.
  template <typename T>
  constexpr uint32_t add_type(const T &type_obj) {
    return add_type("", type_obj);
  }

  // Register a top-level ELF symbol declaration in decl_data.
  // Convention: FUNC type_idx denotes a function; CLASS type_idx denotes a constructor.
  template <uint32_t N>
  constexpr void add_decl(const char (&name)[N], ATSigFlag flag,
                          uint32_t type_idx) {
    std::string_view name_str(name, N);
    for (uint32_t i = 0; i < decl_names.size(); i++) {
      if (name_str == decl_names[i])
        throw "Duplicate symbol name";
    }
    decl_names.push_back(name_str);
    auto blob = type_to_bytes(ATSigDecl<N - 1>{type_idx, flag, name});
    for (uint32_t i = 0; i < blob.size(); ++i) {
      decl_data.push_back(blob[i]);
    }
  }
  
  // Look up a previously registered named type index.
  constexpr uint32_t idx(std::string_view name) const {
    if (name == "")
      throw "Cannot query unnamed type";
    for (uint32_t i = 0; i < names.size(); ++i) {
      if (names[i] == name)
        return i;
    }
    throw "Type not found"; // This will show up as error when there are actual
                            // error in declaration
  }
  
  // Patch all offsets and assemble [ATSigHeader][decl_data][type_data]
  constexpr auto finalize() {
    correct_offsets();
    patch_decl();
    patch_types();
    auto header = type_to_bytes(ATSigHeader{
        ATSIG_MAGIC, ATSIG_VERSION, static_cast<uint32_t>(decl_data.size())});
    std::vector<uint8_t> out(sizeof(header) + decl_data.size() +
                             type_data.size());
    size_t cursor = 0;
    for (uint32_t i = 0; i < header.size(); ++i)
      out[cursor++] = header[i];
    for (uint32_t i = 0; i < decl_data.size(); ++i)
      out[cursor++] = decl_data[i];
    for (uint32_t i = 0; i < type_data.size(); ++i)
      out[cursor++] = type_data[i];
    return out;
  }
};


// Materializes a transient std::vector<uint8_t> produced by `Fn{}` into a
// fixed-size std::array<uint8_t, N> inside `consteval` so no heap allocation
// escapes constant evaluation.
// Usage:
// __attribute__((section(".at.sigs"), used))
// auto sigs_section[] = emit_atsig_section([](){
//   ATSigRegistry reg;
//   ...
//   return reg.finalize();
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

