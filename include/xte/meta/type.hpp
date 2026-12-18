#ifndef DETAIL_XTE_HEADER_META_TYPE
#	define DETAIL_XTE_HEADER_META_TYPE

namespace xte {
	template<typename simple_type>
	using type = simple_type;

	template<typename class_type, typename simple_type>
	using member_type = simple_type class_type::*;
}

#endif
