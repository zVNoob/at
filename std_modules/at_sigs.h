#ifndef ATSG_SIGS_H
#define ATSG_SIGS_H

#include <array>
#include <cstdint>
#include <cstddef>
#include <initializer_list>
#include <utility>
#include <memory>
#include <vector>
#include <concepts>
#include <cstring>

constexpr uint16_t ATSG_VERSION = 5u;

struct __attribute__((packed, aligned(4)))  ATSigHeader {
	uint16_t magic;
	uint16_t version;
	uint32_t decl_length;
};

enum class ATSigTag : uint32_t {
	PRIM_VOID = 0u,
	PRIM_INT,
	PRIM_DECIMAL,
	PRIM_STRING,
	FUNC,
	ARRAY,
	POINTER,
	CLASS,
};

struct __attribute__((packed, aligned(4))) ATSigType {
	ATSigTag tag;
};

struct __attribute__((packed, aligned(4))) ATSigTypePrim {
	ATSigTag tag;
};

constexpr ATSigTypePrim at_type_prim(ATSigTag tag) noexcept {
	return ATSigTypePrim{tag};
}

template <uint32_t N> 
struct __attribute__((packed, aligned(4))) ATSigTypeFunc {
	ATSigTag tag = ATSigTag::FUNC;
	uint32_t return_type_off;
	uint32_t param_count = N;
	uint32_t param_type_off[N];
};

template <std::convertible_to<uint32_t>... Indices>
constexpr auto at_type_func(uint32_t return_type_idx, Indices... param_type_idx) {
	constexpr uint32_t N = static_cast<uint32_t>(sizeof...(Indices));
	return ATSigTypeFunc<N>{
		.tag = ATSigTag::FUNC,
		.return_type_off = return_type_idx,
		.param_count = N,
		.param_type_off = {static_cast<uint32_t>(param_type_idx)...}
	};
}

struct __attribute__((packed, aligned(4))) ATSigTypeArray {
	ATSigTag tag = ATSigTag::ARRAY;
	uint32_t member_type_off;
};

constexpr auto at_type_array(uint32_t member_type_idx) noexcept {
	return ATSigTypeArray{ATSigTag::ARRAY, member_type_idx};
}

struct __attribute__((packed, aligned(4))) ATSigTypePointer {
	ATSigTag tag = ATSigTag::POINTER;
	uint32_t underlying_type_off;
};

constexpr ATSigTypePointer at_type_pointer(uint32_t underlying_type_idx) noexcept {
	return ATSigTypePointer{ATSigTag::POINTER, underlying_type_idx};
}

enum class ATSigFlag : uint16_t {
	PUBLIC = 0u,
	CONST = 1u,
	PROTECTED = 2u,
	PRIVATE = 4u
};

constexpr ATSigFlag operator|(ATSigFlag a, ATSigFlag b) noexcept {
    return static_cast<ATSigFlag>(static_cast<uint16_t>(a) | static_cast<uint16_t>(b));
}

// Member: [type_off:4][flags:2][name_len:2][name:N bytes]
// Constructor takes const char(&)[N+1] where N is string length (excluding null)
template <uint32_t N>
struct __attribute__((packed, aligned(4))) ATSigTypeMember {
	uint32_t type_off;
	ATSigFlag flags;
	uint16_t name_len = N;
	uint8_t name_literal[N];

	constexpr ATSigTypeMember(uint32_t type_idx, ATSigFlag flags, const char (&name)[N+1]) {
		this->type_off = type_idx;
		this->flags = flags;
		this->name_len = static_cast<uint16_t>(N);
		for (uint32_t i = 0; i < N; ++i) {
			this->name_literal[i] = static_cast<uint8_t>(name[i]);
		}
	}
};

// Deduction guide: "foo" is const char[4], M=4, maps to ATSigTypeMember<3> (N=M-1=3)
template <uint32_t M>
ATSigTypeMember(uint32_t, ATSigFlag, const char (&)[M]) -> ATSigTypeMember<M - 1>;

// Class type: [tag:4][ctor_type_off:4][parent_count:4][parent_ids...][field_count:4][fields_data...]
template <uint32_t ParentCount, uint32_t FieldCount, std::size_t MembersBytes>
struct __attribute__((packed, aligned(4))) ATSigTypeClass {
    ATSigTag tag = ATSigTag::CLASS;
    uint32_t constructor_type_off;
    uint32_t parent_count = ParentCount;
    uint32_t parent_type_off[ParentCount];
    uint32_t field_count = FieldCount;
    uint8_t fields_data[MembersBytes];
};

// Copy a POD object's bytes into a byte array (replacement for std::bit_cast with array target)
template <typename T, std::size_t N>
constexpr void copy_pod_to_bytes(const T& src, uint8_t (&dst)[N]) {
    static_assert(sizeof(T) <= N, "destination too small");
    static_assert(std::is_trivially_copyable_v<T>, "T must be trivially copyable");
    std::memcpy(dst, &src, sizeof(T));
}

template <std::size_t ParentCount, uint32_t... MemberLens>
constexpr auto at_type_class(
	uint32_t ctor_type_idx,
	const std::array<uint32_t, ParentCount>& parent_idx,
	ATSigTypeMember<MemberLens>... members) noexcept {
	constexpr uint32_t FieldCount = sizeof...(MemberLens);
	constexpr std::size_t MembersBytes = (sizeof(ATSigTypeMember<MemberLens>) + ... + 0);
	ATSigTypeClass<static_cast<uint32_t>(ParentCount), FieldCount, MembersBytes> out{
		.tag = ATSigTag::CLASS,
		.constructor_type_off = ctor_type_idx,
		.parent_count = static_cast<uint32_t>(ParentCount),
		.parent_type_off = {},
		.field_count = FieldCount,
		.fields_data = {}
	};
	
	// Copy parent indices
	for (std::size_t i = 0; i < ParentCount; ++i) {
		out.parent_type_off[i] = parent_idx[i];
	}
	
	// Copy each member into fields_data using memcpy
	std::size_t cursor = 0;
	auto append_member = [&](const auto& m) {
		copy_pod_to_bytes(m, out.fields_data);
		cursor += sizeof(m);
	};
	(append_member(members), ...);
	return out;
}

// Overload when there are no parent classes
template <uint32_t... MemberLens>
constexpr auto at_type_class(uint32_t ctor_idx, ATSigTypeMember<MemberLens>... members) noexcept {
    return at_type_class<0>(ctor_idx, std::array<uint32_t, 0>{}, members...);
}

#endif //ATSG_SIeGS_H
