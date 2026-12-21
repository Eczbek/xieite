#ifndef DETAIL_XTE_HEADER_TYPE_ID
#	define DETAIL_XTE_HEADER_TYPE_ID
#
#	include "./aliases.hpp"
#	include "./meta/state.hpp"

namespace DETAIL_XTE::type_id {
	inline constexpr auto impl = xte::state<>.set<0uz>;
}

namespace xte {
	template<typename>
	constexpr xte::uz type_id = DETAIL_XTE::type_id::impl.set<(DETAIL_XTE::type_id::impl.get<[]{}> + 1)>.template get<> - 1;
}

#endif
