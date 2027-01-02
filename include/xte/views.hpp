#ifndef DETAIL_XTE_HEADER_VIEWS
#	define DETAIL_XTE_HEADER_VIEWS
#
#	include <iterator>
#	include <ranges>

namespace xte {
	template<typename iter_type, typename sentinel_type = iter_type, std::ranges::subrange_kind kind = (std::sized_sentinel_for<sentinel_type, iter_type> ? std::ranges::subrange_kind::sized : std::ranges::subrange_kind::unsized)>
	struct owning_subrange : std::ranges::subrange<iter_type, sentinel_type, kind> {
		using std::ranges::subrange<iter_type, sentinel_type, kind>::subrange;
	};
}

#endif
