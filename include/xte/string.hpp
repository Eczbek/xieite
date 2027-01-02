#ifndef DETAIL_XTE_HEADER_STRING
#	define DETAIL_XTE_HEADER_STRING
#
#	include "./aliases.hpp"
#	include "./array.hpp"
#	include "./class_traits.hpp"
#	include "./compare.hpp"
#	include "./fundamental_traits.hpp"
#	include "./in_place.hpp"
#	include "./init_list.hpp"
#	include "./macros.hpp"
#	include "./meta/req.hpp"
#	include "./meta/type.hpp"
#	include "./qual_traits.hpp"
#	include "./string_view.hpp"
#	include <compare>
#	include <format>
#	include <iterator>
#	include <memory>
#	include <ranges>
#	include <string_view>

namespace xte {
	template<xte::is_char char_type, xte::is_allocator allocator_type = std::allocator<char_type>>
	struct string_base
		: xte::contiguous_container_aliases<char_type>
		, xte::dynamic_container_aliases<allocator_type>
	{
	private:
		xte::array<char_type, allocator_type> _data;

	public:
		[[nodiscard]] constexpr explicit(false) string_base() noexcept = default;

		[[nodiscard]] constexpr explicit string_base(allocator_type const& allocator) noexcept
			: _data(allocator)
		{}

		[[nodiscard]] constexpr explicit string_base(allocator_type&& allocator) noexcept
			: _data(xte::as_xvalue(allocator))
		{}

		[[nodiscard]] constexpr explicit(false) string_base(xte::string_base<char_type, allocator_type> const& other)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: _data(other._data)
		{}

		[[nodiscard]] constexpr string_base(xte::string_base<char_type, allocator_type> const& other, [:^^allocator_type:] const& allocator)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: _data(other._data, allocator)
		{}

		[[nodiscard]] constexpr string_base(xte::string_base<char_type, allocator_type> const& other, [:^^allocator_type:]&& allocator)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: _data(other._data, xte::as_xvalue(allocator))
		{}

		[[nodiscard]] constexpr explicit(false) string_base(xte::string_base<char_type, allocator_type>&& other) noexcept
			: _data(xte::as_xvalue(other._data))
		{}

		[[nodiscard]] constexpr string_base(xte::string_base<char_type, allocator_type>&& other, allocator_type const& allocator) noexcept
			: _data(xte::as_xvalue(other._data), allocator)
		{}

		[[nodiscard]] constexpr string_base(xte::string_base<char_type, allocator_type>&& other, allocator_type&& allocator) noexcept
			: _data(xte::as_xvalue(other._data), xte::as_xvalue(allocator))
		{}

		[[nodiscard]] constexpr explicit string_base(xte::string_view_base<char_type> view)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: xte::string_base<char_type, allocator_type>(std::from_range, view)
		{}

		[[nodiscard]] constexpr string_base(xte::string_view_base<char_type> view, allocator_type const& allocator)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: xte::string_base<char_type, allocator_type>(std::from_range, view, allocator)
		{}

		[[nodiscard]] constexpr string_base(xte::string_view_base<char_type> view, allocator_type&& allocator)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: xte::string_base<char_type, allocator_type>(std::from_range, view, xte::as_xvalue(allocator))
		{}

		[[nodiscard]] constexpr explicit(false) string_base(xte::init_list<char_type> init_list)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: xte::string_base<char_type, allocator_type>(std::from_range, xte::as_xvalue(init_list))
		{}

		[[nodiscard]] constexpr string_base(xte::init_list<char_type> init_list, allocator_type const& allocator)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: xte::string_base<char_type, allocator_type>(std::from_range, xte::as_xvalue(init_list), allocator)
		{}

		[[nodiscard]] constexpr string_base(xte::init_list<char_type> init_list, allocator_type&& allocator)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: xte::string_base<char_type, allocator_type>(std::from_range, xte::as_xvalue(init_list), xte::as_xvalue(allocator))
		{}

		[[nodiscard]] constexpr string_base(std::from_range_t, auto&& range) XTE_CONSTRUCTS(
			(_data, (std::from_range, XTE_FWD(range))),
			(this->_data.size() && this->_data.back()) ? this->_data.append() : void()
		)

		[[nodiscard]] constexpr string_base(std::from_range_t, auto&& range, allocator_type const& allocator) XTE_CONSTRUCTS(
			(_data, (std::from_range, XTE_FWD(range), allocator)),
			(this->_data.size() && this->_data.back()) ? this->_data.append() : void()
		)

		[[nodiscard]] constexpr string_base(std::from_range_t, auto&& range, allocator_type&& allocator) XTE_CONSTRUCTS(
			(_data, (std::from_range, XTE_FWD(range), xte::as_xvalue(allocator))),
			(this->_data.size() && this->_data.back()) ? this->_data.append() : void()
		)

		[[nodiscard]] constexpr string_base(std::input_iterator auto begin, std::sentinel_for<decltype(begin)> auto end)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: xte::string_base<char_type, allocator_type>(std::from_range, std::ranges::subrange(begin, end))
		{}

		[[nodiscard]] constexpr string_base(std::input_iterator auto begin, std::sentinel_for<decltype(begin)> auto end, allocator_type const& allocator)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: xte::string_base<char_type, allocator_type>(std::from_range, std::ranges::subrange(begin, end), allocator)
		{}

		[[nodiscard]] constexpr string_base(std::input_iterator auto begin, std::sentinel_for<decltype(begin)> auto end, allocator_type&& allocator)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: xte::string_base<char_type, allocator_type>(std::from_range, std::ranges::subrange(begin, end), xte::as_xvalue(allocator))
		{}

	private:
		constexpr string_base(decltype(xte::private_tag), char_type const* data, auto&& allocator)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: _data(XTE_FWD(allocator))
		{
			if (data) do {
				this->_data.append(*data);
			} while (*data++);
		}

	public:
		[[nodiscard]] constexpr explicit(false) string_base(xte::is_implicitly_convertible_noex<char_type const*> auto&& range)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: xte::string_base<char_type, allocator_type>(xte::private_tag, XTE_FWD(range), allocator_type())
		{}

		[[nodiscard]] constexpr string_base(xte::is_implicitly_convertible_noex<char_type const*> auto&& range, allocator_type const& allocator)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: xte::string_base<char_type, allocator_type>(xte::private_tag, XTE_FWD(range), allocator)
		{}

		[[nodiscard]] constexpr string_base(xte::is_implicitly_convertible_noex<char_type const*> auto&& range, allocator_type&& allocator)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: xte::string_base<char_type, allocator_type>(xte::private_tag, XTE_FWD(range), xte::as_xvalue(allocator))
		{}

	private:
		constexpr string_base(decltype(xte::private_tag), char_type const* data, xte::uz size, auto&& allocator)
			: _data(XTE_FWD(allocator))
		{
			this->_data.reserve_total(size);
			while (size--) {
				this->_data.append(*data++);
			}
			if (!this->_data.size() || this->_data.back()) {
				this->_data.append();
				return;
			}
			if ((this->_data.size() > 1) && !this->_data.back(1)) {
				this->_data.pop_back();
			}
		}

	public:
		[[nodiscard]] constexpr string_base(char_type const* data, xte::uz size)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: xte::string_base<char_type, allocator_type>(xte::private_tag, data, size, allocator_type())
		{}

		[[nodiscard]] constexpr string_base(char_type const* data, xte::uz size, allocator_type const& allocator)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: xte::string_base<char_type, allocator_type>(xte::private_tag, data, size, allocator)
		{}

		[[nodiscard]] constexpr string_base(char_type const* data, xte::uz size, allocator_type&& allocator)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: xte::string_base<char_type, allocator_type>(xte::private_tag, data, size, xte::as_xvalue(allocator))
		{}

		template<xte::uz size>
		[[nodiscard]] constexpr explicit(false) string_base(xte::type<char_type[size]> const& data)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: xte::string_base<char_type, allocator_type>(data, size)
		{}

		template<xte::uz size>
		[[nodiscard]] constexpr string_base(xte::type<char_type[size]> const& data, allocator_type const& allocator)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: xte::string_base<char_type, allocator_type>(data, size, allocator)
		{}

		template<xte::uz size>
		[[nodiscard]] constexpr string_base(xte::type<char_type[size]> const& data, allocator_type&& allocator)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: xte::string_base<char_type, allocator_type>(data, size, xte::as_xvalue(allocator))
		{}

		[[nodiscard]] constexpr explicit string_base(xte::uz size, char_type fill = '\0')
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: _data(size, fill)
		{
			this->_data.append();
		}

		[[nodiscard]] constexpr explicit string_base(xte::uz size, char_type fill, allocator_type const& allocator)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: _data(size, fill, allocator)
		{
			this->_data.append();
		}

		[[nodiscard]] constexpr explicit string_base(xte::uz size, char_type fill, allocator_type&& allocator)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			: _data(size, fill, xte::as_xvalue(allocator))
		{
			this->_data.append();
		}

		constexpr xte::string_base<char_type, allocator_type>& operator=(xte::string_base<char_type, allocator_type> const& other) &
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			this->_data = other._data;
			return *this;
		}

		constexpr xte::string_base<char_type, allocator_type>& operator=(xte::string_base<char_type, allocator_type>&& other) & noexcept {
			this->_data = xte::as_xvalue(other._data);
			return *this;
		}

		template<std::ranges::input_range range_type>
		constexpr auto operator=(range_type&& range) &
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			requires (!xte::is_derived_from<range_type, xte::string_base<char_type, allocator_type>>
				&& requires { static_cast<char_type>(xte::like<range_type>(*xte::as_lvalue(std::ranges::begin(range)))); })
		{
			this->_data = XTE_FWD(range);
			if (!this->_data.size() || this->_data.back()) {
				this->_data.append();
			}
			return *this;
		}

		[[nodiscard]] constexpr auto* data(this auto&& self) noexcept {
			return self._data.data();
		}

		[[nodiscard]] constexpr xte::uz size() const noexcept {
			return this->_data.size() - !!this->_data.size();
		}

		[[nodiscard]] constexpr xte::uz capacity() const noexcept {
			return this->_data.capacity() - !!this->_data.capacity();
		}

		[[nodiscard]] constexpr allocator_type get_allocator() const noexcept {
			return this->_data.get_allocator();
		}

		template<xte::uz rhs_size>
		[[nodiscard]] friend constexpr std::strong_ordering operator<=>(xte::string_base<char_type, allocator_type> lhs, xte::type<char_type[rhs_size]> const& rhs) noexcept {
			return lhs <=> xte::string_view_base<char_type>(rhs);
		}

		template<xte::uz rhs_size>
		[[nodiscard]] friend constexpr bool operator==(xte::string_base<char_type, allocator_type> lhs, xte::type<char_type[rhs_size]> const& rhs) noexcept {
			return lhs == xte::string_view_base<char_type>(rhs);
		}

		[[nodiscard]] constexpr char_type const* c_str() const noexcept {
			return this->_data.data();
		}

		[[nodiscard]] constexpr auto* begin(this auto&& self) noexcept {
			return self.data();
		}

		[[nodiscard]] constexpr char_type const* cbegin() const noexcept {
			return this->begin();
		}

		[[nodiscard]] constexpr auto* end(this auto&& self) noexcept {
			return self.begin() + self.size();
		}

		[[nodiscard]] constexpr char_type const* cend() const noexcept {
			return this->end();
		}

		[[nodiscard]] constexpr auto rbegin(this auto&& self) noexcept {
			return std::reverse_iterator(self.end());
		}

		[[nodiscard]] constexpr auto crbegin() const noexcept {
			return this->rbegin();
		}

		[[nodiscard]] constexpr auto rend(this auto&& self) noexcept {
			return std::reverse_iterator(self.begin());
		}

		[[nodiscard]] constexpr auto crend() const noexcept {
			return this->rend();
		}

		[[nodiscard]] constexpr auto&& front(this auto&& self, xte::uz index = 0) noexcept {
			return XTE_FWD(self)._data.front(index);
		}
		
		[[nodiscard]] constexpr auto&& back(this auto&& self, xte::uz index = 0) noexcept {
			return XTE_FWD(self)._data.back(index + 1);
		}

		[[nodiscard]] constexpr auto&& operator[](this auto&& self, xte::uz index) noexcept {
			return XTE_FWD(self)._data[index];
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> subview(xte::uz index, xte::uz size = -1uz) const noexcept {
			return xte::string_view_base<char_type>(*this).subview(index, size);
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> substr(xte::uz index, xte::uz size = -1uz) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; }) {
			return (index < this->size()) ? xte::string_base<char_type, allocator_type>(this->begin() + index, this->begin() + index + xte::min(this->size() - index, size)) : "";
		}

		[[nodiscard]] constexpr bool contains(xte::string_view_base<char_type> pattern) const noexcept {
			return xte::string_view_base<char_type>(*this).contains(pattern);
		}

		[[nodiscard]] constexpr bool contains(char_type c) const noexcept {
			return xte::string_view_base<char_type>(*this).contains(c);
		}

		[[nodiscard]] constexpr bool starts_with(xte::string_view_base<char_type> pattern) const noexcept {
			return xte::string_view_base<char_type>(*this).starts_with(pattern);
		}

		[[nodiscard]] constexpr bool starts_with(char_type c) const noexcept {
			return xte::string_view_base<char_type>(*this).starts_with(c);
		}

		[[nodiscard]] constexpr bool ends_with(xte::string_view_base<char_type> pattern) const noexcept {
			return xte::string_view_base<char_type>(*this).ends_with(pattern);
		}

		[[nodiscard]] constexpr bool ends_with(char_type c) const noexcept {
			return xte::string_view_base<char_type>(*this).ends_with(c);
		}

		[[nodiscard]] constexpr xte::uz find(xte::string_view_base<char_type> pattern) const noexcept {
			return xte::string_view_base<char_type>(*this).find(pattern);
		}

		[[nodiscard]] constexpr xte::uz find(char_type c) const noexcept {
			return xte::string_view_base<char_type>(*this).find(c);
		}

		[[nodiscard]] constexpr xte::uz find_last(xte::string_view_base<char_type> pattern) const noexcept {
			return xte::string_view_base<char_type>(*this).find_last(pattern);
		}

		[[nodiscard]] constexpr xte::uz find_last(char_type c) const noexcept {
			return xte::string_view_base<char_type>(*this).find_last(c);
		}

		[[nodiscard]] constexpr xte::uz find_any_of(xte::string_view_base<char_type> chars) const noexcept {
			return xte::string_view_base<char_type>(*this).find_any_of(chars);
		}

		[[nodiscard]] constexpr xte::uz find_any_of(char_type c) const noexcept {
			return xte::string_view_base<char_type>(*this).find_any_of(c);
		}

		[[nodiscard]] constexpr xte::uz find_last_of(xte::string_view_base<char_type> chars) const noexcept {
			return xte::string_view_base<char_type>(*this).find_last_of(chars);
		}

		[[nodiscard]] constexpr xte::uz find_last_of(char_type c) const noexcept {
			return xte::string_view_base<char_type>(*this).find_last_of(c);
		}

		[[nodiscard]] constexpr xte::uz find_not_of(xte::string_view_base<char_type> chars) const noexcept {
			return xte::string_view_base<char_type>(*this).find_not_of(chars);
		}

		[[nodiscard]] constexpr xte::uz find_not_of(char_type c) const noexcept {
			return xte::string_view_base<char_type>(*this).find_not_of(c);
		}

		[[nodiscard]] constexpr xte::uz find_last_not_of(xte::string_view_base<char_type> chars) const noexcept {
			return xte::string_view_base<char_type>(*this).find_last_not_of(chars);
		}

		[[nodiscard]] constexpr xte::uz find_last_not_of(char_type c) const noexcept {
			return xte::string_view_base<char_type>(*this).find_last_not_of(c);
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> after(xte::string_view_base<char_type> pattern) const noexcept {
			return xte::string_view_base<char_type>(*this).after(pattern);
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> after(char_type c) const noexcept {
			return xte::string_view_base<char_type>(*this).after(c);
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_after(xte::string_view_base<char_type> pattern) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->after(pattern));
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_after(char_type c) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->after(c));
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> after_last(xte::string_view_base<char_type> pattern) const noexcept {
			return xte::string_view_base<char_type>(*this).after_last(pattern);
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> after_last(char_type c) const noexcept {
			return xte::string_view_base<char_type>(*this).after_last(c);
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_after_last(xte::string_view_base<char_type> pattern) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->after_last(pattern));
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_after_last(char_type c) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->after_last(c));
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> after_any_of(xte::string_view_base<char_type> chars) const noexcept {
			return xte::string_view_base<char_type>(*this).after_any_of(chars);
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> after_any_of(char_type c) const noexcept {
			return xte::string_view_base<char_type>(*this).after_any_of(c);
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_after_any_of(xte::string_view_base<char_type> chars) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->after_any_of(chars));
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_after_any_of(char_type c) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->after_any_of(c));
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> before(xte::string_view_base<char_type> pattern) const noexcept {
			return xte::string_view_base<char_type>(*this).before(pattern);
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> before(char_type c) const noexcept {
			return xte::string_view_base<char_type>(*this).before(c);
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_before(xte::string_view_base<char_type> pattern) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->before(pattern));
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_before(char_type c) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->before(c));
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> before_last(xte::string_view_base<char_type> pattern) const noexcept {
			return xte::string_view_base<char_type>(*this).before_last(pattern);
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> before_last(char_type c) const noexcept {
			return xte::string_view_base<char_type>(*this).before_last(c);
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_before_last(xte::string_view_base<char_type> pattern) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->before_last(pattern));
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_before_last(char_type c) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->before_last(c));
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> before_any_of(xte::string_view_base<char_type> chars) const noexcept {
			return xte::string_view_base<char_type>(*this).before_any_of(chars);
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> before_any_of(char_type c) const noexcept {
			return xte::string_view_base<char_type>(*this).before_any_of(c);
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_before_any_of(xte::string_view_base<char_type> chars) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->before_any_of(chars));
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_before_any_of(char_type c) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->before_any_of(c));
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> between(xte::string_view_base<char_type> start, xte::string_view_base<char_type> end) const noexcept {
			return xte::string_view_base<char_type>(*this).between(start, end);
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> between(char_type start, xte::string_view_base<char_type> end) const noexcept {
			return xte::string_view_base<char_type>(*this).between(start, end);
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> between(xte::string_view_base<char_type> start, char_type end) const noexcept {
			return xte::string_view_base<char_type>(*this).between(start, end);
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> between(char_type start, char_type end) const noexcept {
			return xte::string_view_base<char_type>(*this).between(start, end);
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_between(xte::string_view_base<char_type> start, xte::string_view_base<char_type> end) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->between(start, end));
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_between(char_type start, xte::string_view_base<char_type> end) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->between(start, end));
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_between(xte::string_view_base<char_type> start, char_type end) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->between(start, end));
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_between(char_type start, char_type end) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->between(start, end));
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> between_first(xte::string_view_base<char_type> start, xte::string_view_base<char_type> end) const noexcept {
			return xte::string_view_base<char_type>(*this).between_first(start, end);
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> between_first(char_type start, xte::string_view_base<char_type> end) const noexcept {
			return xte::string_view_base<char_type>(*this).between_first(start, end);
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> between_first(xte::string_view_base<char_type> start, char_type end) const noexcept {
			return xte::string_view_base<char_type>(*this).between_first(start, end);
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> between_first(char_type start, char_type end) const noexcept {
			return xte::string_view_base<char_type>(*this).between_first(start, end);
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_between_first(xte::string_view_base<char_type> start, xte::string_view_base<char_type> end) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->between_first(start, end));
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_between_first(char_type start, xte::string_view_base<char_type> end) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->between_first(start, end));
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_between_first(xte::string_view_base<char_type> start, char_type end) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->between_first(start, end));
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_between_first(char_type start, char_type end) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->between_first(start, end));
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> between_last(xte::string_view_base<char_type> start, xte::string_view_base<char_type> end) const noexcept {
			return xte::string_view_base<char_type>(*this).between_last(start, end);
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> between_last(char_type start, xte::string_view_base<char_type> end) const noexcept {
			return xte::string_view_base<char_type>(*this).between_last(start, end);
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> between_last(xte::string_view_base<char_type> start, char_type end) const noexcept {
			return xte::string_view_base<char_type>(*this).between_last(start, end);
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> between_last(char_type start, char_type end) const noexcept {
			return xte::string_view_base<char_type>(*this).between_last(start, end);
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_between_last(xte::string_view_base<char_type> start, xte::string_view_base<char_type> end) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->between_last(start, end));
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_between_last(char_type start, xte::string_view_base<char_type> end) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->between_last(start, end));
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_between_last(xte::string_view_base<char_type> start, char_type end) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->between_last(start, end));
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_between_last(char_type start, char_type end) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->between_last(start, end));
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> between_any_of(xte::string_view_base<char_type> start, xte::string_view_base<char_type> end) const noexcept {
			return xte::string_view_base<char_type>(*this).between_any_of(start, end);
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> between_any_of(char_type start, xte::string_view_base<char_type> end) const noexcept {
			return xte::string_view_base<char_type>(*this).between_any_of(start, end);
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> between_any_of(xte::string_view_base<char_type> start, char_type end) const noexcept {
			return xte::string_view_base<char_type>(*this).between_any_of(start, end);
		}

		[[nodiscard]] constexpr xte::string_view_base<char_type> between_any_of(char_type start, char_type end) const noexcept {
			return xte::string_view_base<char_type>(*this).between_any_of(start, end);
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_between_any_of(xte::string_view_base<char_type> start, xte::string_view_base<char_type> end) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->between_any_of(start, end));
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_between_any_of(char_type start, xte::string_view_base<char_type> end) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->between_any_of(start, end));
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_between_any_of(xte::string_view_base<char_type> start, char_type end) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->between_any_of(start, end));
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> str_between_any_of(char_type start, char_type end) const
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			return xte::string_base<char_type, allocator_type>(this->between_any_of(start, end));
		}

		constexpr void reset() noexcept {
			this->_data.reset();
		}

		constexpr void resize(xte::uz size, char_type fill = '\0') &
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			this->reserve_total(size + 1);
			while (this->size() < size) {
				this->append(fill);
			}
			this->erase(size, -1uz);
		}

		constexpr void reserve(xte::uz additional_size = 1) &
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			this->_data.reserve(additional_size);
		}

		constexpr void reserve_total(xte::uz total_size) &
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			this->_data.reserve_total(total_size + !!total_size);
		}

		constexpr void reserve_and_init(xte::uz additional_size, xte::is_invocable<xte::uz(char_type*, xte::uz)> auto&& op) &
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			this->_data.reserve_and_init(additional_size, XTE_FWD(op));
			if (this->_data.size() && this->_data.back()) {
				this->_data.append();
			}
		}

		constexpr void shrink_to_fit() &
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			this->_data.shrink_to_fit();
		}

		constexpr void insert(xte::uz index, char_type c = '\0') &
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			this->_data.insert(xte::min(index, this->size()), c);
			if (this->_data.back()) {
				this->_data.append();
			}
		}

		template<std::ranges::input_range range_type = xte::string_view_base<char_type>>
		constexpr void insert(xte::uz index, range_type&& range) &
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			requires xte::is_constructible<char_type, decltype(xte::like<range_type>(*xte::as_lvalue(std::ranges::begin(range))))>
		{
			index = xte::min(index, this->size());
			xte::uz old_size = this->size();
			this->insert_range(index, XTE_FWD(range));
			xte::uz range_size = this->size() - old_size;
			if (range_size && !this->_data[index + range_size - 1]) {
				this->erase(index + range_size - 1);
			}
		}

		template<std::ranges::input_range range_type = xte::string_view_base<char_type>>
		constexpr void insert_range(xte::uz index, range_type&& range)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			requires xte::is_constructible<char_type, decltype(xte::like<range_type>(*xte::as_lvalue(std::ranges::begin(range))))>
		{
			this->_data.insert_range(xte::min(index, this->size()), XTE_FWD(range));
			if (!this->_data.size() || this->_data.back()) {
				this->_data.append();
			}
		}

		constexpr void insert_fill(xte::uz index, xte::uz count, char_type fill) &
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			this->_data.insert_fill(xte::min(index, this->size()), count, fill);
		}

		constexpr void erase(xte::uz index, xte::uz count = 1) & noexcept {
			if (index <= this->size()) {
				this->_data.erase(index, xte::min(count, this->size() - index));
			}
		}

		constexpr void append(char_type c = '\0') &
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			this->insert(-1uz, c);
		}

		template<typename range_type = xte::string_view_base<char_type>>
		constexpr auto append(range_type&& range) & XTE_RETURNS(
			this->insert(-1uz, XTE_FWD(range))
		)

		template<typename range_type = xte::string_view_base<char_type>>
		constexpr auto append_range(range_type&& range) & XTE_RETURNS(
			this->insert_range(-1uz, XTE_FWD(range))
		)

		constexpr void prepend(char_type c = '\0') &
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			this->insert(0, c);
		}

		template<typename range_type = xte::string_view_base<char_type>>
		constexpr auto prepend(range_type&& range) & XTE_RETURNS(
			this->insert(0, XTE_FWD(range))
		)

		template<typename range_type = xte::string_view_base<char_type>>
		constexpr auto prepend_range(range_type&& range) & XTE_RETURNS(
			this->insert_range(0, XTE_FWD(range))
		)

		constexpr char_type pop_back() noexcept {
			char_type last = this->back();
			this->erase(this->size() - 1);
			return last;
		}

		[[nodiscard]] friend constexpr auto operator+(xte::string_base<char_type, allocator_type> lhs, auto&& rhs) XTE_RETURNS(
			auto(xte::as_xvalue(lhs += XTE_FWD(rhs)))
		)

		[[nodiscard]] friend constexpr xte::string_base<char_type, allocator_type> operator+(char_type lhs, xte::string_base<char_type, allocator_type> rhs)
			noexcept(requires(xte::uz n) { { rhs._allocator.allocate(n) } noexcept; })
		{
			rhs.insert(0, lhs);
			return xte::as_xvalue(rhs);
		}

		[[nodiscard]] friend constexpr auto operator+(xte::req_not<[]<xte::is_derived_from<xte::string_base<char_type, allocator_type>>>{}> auto&& lhs, xte::string_base<char_type, allocator_type> rhs) XTE_RETURNS(
			rhs.insert(0, XTE_FWD(lhs)),
			auto(xte::as_xvalue(rhs))
		)

		constexpr xte::string_base<char_type, allocator_type>& operator+=(char_type rhs)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			this->append(rhs);
			return *this;
		}

		constexpr auto operator+=(auto&& rhs) XTE_RETURNS(
			this->append(XTE_FWD(rhs)),
			*this
		)

		constexpr void replace(xte::string_view_base<char_type> current, xte::string_view_base<char_type> with)
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			xte::string_base<char_type, allocator_type> result;
			xte::uz start = 0;
			while (true) {
				auto rest = this->subview(start);
				xte::uz next = rest.find(current);
				result += rest.subview(0, next);
				if (!~next) {
					break;
				}
				result += with;
				start += next + current.size();
			}
			*this = xte::as_xvalue(result);
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> quoted(this auto quoted, char_type delim = '"', char_type escape = '\\')
			noexcept(requires(xte::uz n) { { quoted._allocator.allocate(n) } noexcept; })
		{
			if (delim != escape) {
				quoted.replace(escape, typename[:^^char_type[]:] { escape, escape });
			}
			quoted.replace(delim, typename[:^^char_type[]:] { escape, delim });
			return delim + xte::as_xvalue(quoted) + delim;
		}

		[[nodiscard]] constexpr xte::string_base<char_type, allocator_type> unquoted(this auto unquoted, char_type delim = '"', char_type escape = '\\')
			noexcept(requires(xte::uz n) { { unquoted._allocator.allocate(n) } noexcept; })
		{
			if ((unquoted.size() > 1) && (unquoted.front() == delim) && (unquoted.back() == delim)) {
				unquoted = unquoted.subview(1, unquoted.size() - 2);
			}
			if (delim != escape) {
				unquoted.replace(typename[:^^char_type[]:] { escape, escape }, escape);
			}
			unquoted.replace(typename[:^^char_type[]:] { escape, delim }, delim);
			return unquoted;
		}
	};

	using string = xte::string_base<char>;
}

namespace xte::literal::string {
	[[nodiscard]] constexpr xte::string operator""_str(char const* data, xte::uz size) noexcept(false) {
		return xte::string(data, size);
	}
}

template<typename allocator_type>
struct std::formatter<xte::string_base<char, allocator_type>> : std::formatter<std::string_view> {
	[[nodiscard]] constexpr auto parse(std::format_parse_context& ctx) noexcept {
		return std::formatter<std::string_view>::parse(ctx);
	}

	[[nodiscard]] auto format(xte::string_base<char, allocator_type> const& string, std::format_context& ctx) const noexcept(false) {
		return std::formatter<std::string_view>::format(std::string_view(string), ctx);
	}
};

#endif
