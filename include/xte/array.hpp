#ifndef DETAIL_XTE_HEADER_DATA_ARRAY
#	define DETAIL_XTE_HEADER_DATA_ARRAY
#
#	include "./address.hpp"
#	include "./aliases.hpp"
#	include "./class_traits.hpp"
#	include "./diagnostic.hpp"
#	include "./exchange.hpp"
#	include "./in_place.hpp"
#	include "./init_list.hpp"
#	include "./macros.hpp"
#	include "./make.hpp"
#	include "./math/clamp.hpp"
#	include "./meta/req.hpp"
#	include "./qual_traits.hpp"
#	include "./range_compare.hpp"
#	include "./range_traits.hpp"
#	include "./views.hpp"
#	include <compare>
#	include <iterator>
#	include <memory>
#	include <new>
#	include <ranges>
#	include <type_traits>

namespace xte {
	template<xte::is_destructible_noex item_type, xte::is_allocator allocator_type = std::allocator<item_type>>
	struct array
		: xte::contiguous_container_aliases<item_type>
		, xte::dynamic_container_aliases<allocator_type>
	{
	private:
		item_type* _data = nullptr;
		xte::uz _size = 0;
		xte::uz _capacity = 0;
		allocator_type _allocator = allocator_type();

		constexpr auto _construct(this xte::array<item_type, allocator_type>& self, xte::uz index, auto&&... args) XTE_RETURNS_FIRST(
			(self._allocator.construct(self._data + index, XTE_FWD(args)...))
			((void)xte::construct(self._data[index], XTE_FWD(args)...))
		)

		constexpr auto _destroy(this xte::array<item_type, allocator_type>& self, xte::uz index) XTE_RETURNS_FIRST(
			(self._allocator.destroy(self._data + index))
			(xte::destroy(self._data[index]))
		)

		constexpr void _reconstruct(xte::uz index, auto&&... args) &
			requires requires(xte::uz n) { { this->_construct(n, XTE_FWD(args)...) } noexcept; }
		{
			this->_destroy(index);
			this->_construct(index, XTE_FWD(args)...);
		}

		template<typename rhs_type>
			requires (!xte::is_arithmetic<item_type> || !xte::is_arithmetic<xte::drop_ref<rhs_type>>)
		constexpr auto _assign(this xte::array<item_type, allocator_type>& self, xte::uz index, rhs_type&& rhs) XTE_RETURNS_FIRST(
			(void(self._data[index] = XTE_FWD(rhs)))
			(void(self._data[index] = xte::make<item_type>(XTE_FWD(rhs))))
			(self._reconstruct(index, XTE_FWD(rhs)))
		)

		constexpr void _assign(xte::uz index, xte::is_arithmetic auto rhs) noexcept
			requires xte::is_arithmetic<item_type>
		{
			this->_data[index] = xte::make<item_type>(rhs);
		}

		constexpr auto _assign(this xte::array<item_type, allocator_type>& self, xte::uz index) XTE_RETURNS_FIRST(
			(void(self._data[index] = item_type()))
			(self._reconstruct(index))
		)

		constexpr void _allocate_at_least(xte::uz total_size) &
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
		{
			if (!total_size) {
				return;
			}
			XTE_DIAGNOSTIC_PUSH((NO_INTERFERENCE_SIZE))
			xte::uz capacity = xte::max(this->_capacity, std::hardware_destructive_interference_size / sizeof(item_type));
			XTE_DIAGNOSTIC_POP()
			while (capacity < total_size) {
				capacity += xte::max(1, capacity / 2);
			}
			this->_data = this->_allocator.allocate(capacity);
			this->_capacity = capacity;
		}

	public:
		[[nodiscard]] constexpr explicit(false) array() noexcept = default;

		[[nodiscard]] constexpr explicit array(allocator_type const& allocator) noexcept
			: _allocator(allocator)
		{}

		[[nodiscard]] constexpr explicit array(allocator_type&& allocator) noexcept
			: _allocator(xte::as_xvalue(allocator))
		{}

	private:
		constexpr array(decltype(xte::private_tag), xte::array<item_type, allocator_type> const& other, auto&& allocator)
			: _allocator(XTE_FWD(allocator))
		{
			this->_allocate_at_least(other._size);
			try {
				for (item_type const& item : other) {
					this->_construct(this->_size, item);
					++this->_size;
				}
			} catch (...) {
				this->reset();
				throw;
			}
		}

	public:
		[[nodiscard]] constexpr explicit(false) array(xte::array<item_type, allocator_type> const& other)
			noexcept(requires(xte::uz n, item_type const item) {
				{ this->_allocator.allocate(n) } noexcept;
				{ this->_construct(n, item) } noexcept; })
			requires requires(xte::uz n, item_type const item) { this->_construct(n, item); }
			: xte::array<item_type, allocator_type>(xte::private_tag, other, std::allocator_traits<allocator_type>::select_on_container_copy_construction(other._allocator))
		{}

		[[nodiscard]] constexpr array(xte::array<item_type, allocator_type> const& other, [:^^allocator_type:] const& allocator)
			noexcept(requires(xte::uz n, item_type const item) {
				{ this->_allocator.allocate(n) } noexcept;
				{ this->_construct(n, item) } noexcept; })
			requires requires(xte::uz n, item_type const item) { this->_construct(n, item); }
			: xte::array<item_type, allocator_type>(xte::private_tag, other, auto(allocator))
		{}

		[[nodiscard]] constexpr array(xte::array<item_type, allocator_type> const& other, [:^^allocator_type:]&& allocator)
			noexcept(requires(xte::uz n, item_type const item) {
				{ this->_allocator.allocate(n) } noexcept;
				{ this->_construct(n, item) } noexcept; })
			requires requires(xte::uz n, item_type const item) { this->_construct(n, item); }
			: xte::array<item_type, allocator_type>(xte::private_tag, other, xte::as_xvalue(allocator))
		{}

	private:
		constexpr array(decltype(xte::private_tag), xte::array<item_type, allocator_type>&& other, auto&& allocator) noexcept
			: _data(xte::exchange(other._data, nullptr))
			, _size(xte::exchange(other._size, 0))
			, _capacity(xte::exchange(other._capacity, 0))
			, _allocator(XTE_FWD(allocator))
		{}

	public:
		[[nodiscard]] constexpr explicit(false) array(xte::array<item_type, allocator_type>&& other) noexcept
			: xte::array<item_type, allocator_type>(xte::private_tag, xte::as_xvalue(other), allocator_type())
		{}

		[[nodiscard]] constexpr array(xte::array<item_type, allocator_type>&& other, [:^^allocator_type:] const& allocator) noexcept
			: xte::array<item_type, allocator_type>(xte::private_tag, xte::as_xvalue(other), allocator)
		{}

		[[nodiscard]] constexpr array(xte::array<item_type, allocator_type>&& other, [:^^allocator_type:]&& allocator) noexcept
			: xte::array<item_type, allocator_type>(xte::private_tag, xte::as_xvalue(other), xte::as_xvalue(allocator))
		{}

		[[nodiscard]] constexpr explicit(false) array(xte::init_list<item_type> init_list)
			noexcept(requires(xte::uz n, decltype(init_list.begin()) iter) {
				{ this->_allocator.allocate(n) } noexcept;
				{ this->_construct(n, xte::as_xvalue(*iter)) } noexcept; })
			requires requires(xte::uz n, decltype(init_list.begin()) iter) { this->_construct(n, xte::as_xvalue(*iter)); }
			: xte::array<item_type, allocator_type>(std::from_range, xte::as_xvalue(init_list))
		{}

		[[nodiscard]] constexpr array(xte::init_list<item_type> init_list, allocator_type const& allocator)
			noexcept(requires(xte::uz n, decltype(init_list.begin()) iter) {
				{ this->_allocator.allocate(n) } noexcept;
				{ this->_construct(n, xte::as_xvalue(*iter)) } noexcept; })
			requires requires(xte::uz n, decltype(init_list.begin()) iter) { this->_construct(n, xte::as_xvalue(*iter)); }
			: xte::array<item_type, allocator_type>(std::from_range, xte::as_xvalue(init_list), allocator)
		{}

		[[nodiscard]] constexpr array(xte::init_list<item_type> init_list, allocator_type&& allocator)
			noexcept(requires(xte::uz n, decltype(init_list.begin()) iter) {
				{ this->_allocator.allocate(n) } noexcept;
				{ this->_construct(n, xte::as_xvalue(*iter)) } noexcept; })
			requires requires(xte::uz n, decltype(init_list.begin()) iter) { this->_construct(n, xte::as_xvalue(*iter)); }
			: xte::array<item_type, allocator_type>(std::from_range, xte::as_xvalue(init_list), xte::as_xvalue(allocator))
		{}

	private:
		template<std::ranges::input_range range_type>
		[[nodiscard]] constexpr array(decltype(xte::private_tag), range_type&& range, auto&& allocator)
			noexcept(requires(xte::uz n, std::ranges::iterator_t<range_type> iter) {
				{ this->_allocator.allocate(n) } noexcept;
				{ this->_construct(n, xte::iter_move_if_owned<range_type>(iter)) } noexcept;
				requires (std::ranges::sized_range<range_type>
					|| requires(item_type item) { { this->_construct(n, xte::as_xvalue_if_noex(item)) } noexcept; }); })
			requires requires(xte::uz n, std::ranges::iterator_t<range_type> iter) {
				this->_construct(n, xte::iter_move_if_owned<range_type>(iter));
				requires (std::ranges::sized_range<range_type>
					|| requires(item_type item) { this->_construct(n, xte::as_xvalue_if_noex(item)); }); }
			: _allocator(XTE_FWD(allocator))
		{
			try {
				if constexpr (std::ranges::sized_range<range_type>) {
					this->_allocate_at_least(std::ranges::size(range));
				}
				auto end = std::ranges::end(range);
				for (auto iter = std::ranges::begin(range); iter != end; ++iter) {
					if constexpr (!std::ranges::sized_range<range_type>) {
						this->reserve(1);
					}
					this->_construct(this->_size, xte::iter_move_if_owned<range_type>(iter));
					++this->_size;
				}
			} catch (...) {
				this->reset();
				throw;
			}
		}

	public:
		[[nodiscard]] constexpr array(std::from_range_t, auto&& range) XTE_CONSTRUCTS(
			((xte::array<item_type, allocator_type>), (xte::private_tag, XTE_FWD(range), allocator_type()))
		)

		[[nodiscard]] constexpr array(std::from_range_t, auto&& range, allocator_type const& allocator) XTE_CONSTRUCTS(
			((xte::array<item_type, allocator_type>), (xte::private_tag, XTE_FWD(range), allocator))
		)

		[[nodiscard]] constexpr array(std::from_range_t, auto&& range, allocator_type&& allocator) XTE_CONSTRUCTS(
			((xte::array<item_type, allocator_type>), (xte::private_tag, XTE_FWD(range), xte::as_xvalue(allocator)))
		)

	private:
		template<typename other_allocator_type>
		[[nodiscard]] constexpr array(decltype(xte::private_tag), xte::array<item_type, other_allocator_type>&& other, auto&& allocator) noexcept
			: _data(xte::exchange(other._data, nullptr))
			, _size(xte::exchange(other._size, 0))
			, _capacity(xte::exchange(other._capacity, 0))
			, _allocator(XTE_FWD(allocator))
		{}

	public:
		template<typename other_allocator_type>
		[[nodiscard]] constexpr array(std::from_range_t, xte::array<item_type, other_allocator_type>&& other) noexcept
			: xte::array<item_type, allocator_type>(xte::private_tag, xte::as_xvalue(other), allocator_type())
		{}

		template<typename other_allocator_type>
		[[nodiscard]] constexpr array(std::from_range_t, xte::array<item_type, other_allocator_type>&& other, allocator_type const& allocator) noexcept
			: xte::array<item_type, allocator_type>(xte::private_tag, xte::as_xvalue(other), allocator)
		{}

		template<typename other_allocator_type>
		[[nodiscard]] constexpr array(std::from_range_t, xte::array<item_type, other_allocator_type>&& other, allocator_type&& allocator) noexcept
			: xte::array<item_type, allocator_type>(xte::private_tag, xte::as_xvalue(other), xte::as_xvalue(allocator))
		{}

		[[nodiscard]] constexpr array(std::input_iterator auto begin, std::sentinel_for<decltype(begin)> auto end) XTE_CONSTRUCTS(
			((xte::array<item_type, allocator_type>), (std::from_range, std::ranges::subrange(begin, end)))
		)

		[[nodiscard]] constexpr array(std::input_iterator auto begin, std::sentinel_for<decltype(begin)> auto end, allocator_type const& allocator) XTE_CONSTRUCTS(
			((xte::array<item_type, allocator_type>), (std::from_range, std::ranges::subrange(begin, end), allocator))
		)

		[[nodiscard]] constexpr array(std::input_iterator auto begin, std::sentinel_for<decltype(begin)> auto end, allocator_type&& allocator) XTE_CONSTRUCTS(
			((xte::array<item_type, allocator_type>), (std::from_range, std::ranges::subrange(begin, end), xte::as_xvalue(allocator)))
		)

	private:
		constexpr array(decltype(xte::private_tag), xte::uz size, auto&& allocator, auto const&... fill_arg)
			noexcept(requires(xte::uz n) {
				{ this->_allocator.allocate(n) } noexcept;
				{ this->_construct(n, fill_arg...) } noexcept; })
			requires requires(xte::uz n) { this->_construct(n, fill_arg...); }
			: _allocator(XTE_FWD(allocator))
		{
			try {
				this->_allocate_at_least(size);
				while (this->_size < size) {
					this->_construct(this->_size, fill_arg...);
					++this->_size;
				}
			} catch (...) {
				this->reset();
				throw;
			}
		}

	public:
		[[nodiscard]] constexpr explicit array(xte::uz size, allocator_type const& allocator) XTE_CONSTRUCTS(
			((xte::array<item_type, allocator_type>), (xte::private_tag, size, allocator))
		)

		[[nodiscard]] constexpr explicit array(xte::uz size, allocator_type&& allocator = allocator_type()) XTE_CONSTRUCTS(
			((xte::array<item_type, allocator_type>), (xte::private_tag, size, xte::as_xvalue(allocator)))
		)

		[[nodiscard]] constexpr array(xte::uz size, item_type const& fill, allocator_type const& allocator) XTE_CONSTRUCTS(
			((xte::array<item_type, allocator_type>), (xte::private_tag, size, allocator, fill))
		)

		[[nodiscard]] constexpr array(xte::uz size, item_type const& fill, allocator_type&& allocator = allocator_type()) XTE_CONSTRUCTS(
			((xte::array<item_type, allocator_type>), (xte::private_tag, size, xte::as_xvalue(allocator), fill))
		)

		constexpr ~array() {
			this->reset();
		}

		constexpr xte::array<item_type, allocator_type>& operator=(xte::array<item_type, allocator_type> const& other) &
			noexcept(requires(xte::uz n, item_type item) {
				{ this->_allocator.allocate(n) } noexcept;
				{ this->_construct(n, item) } noexcept; })
			requires requires(xte::uz n, item_type item) { this->_construct(n, item); }
		{
			if (this != xte::address(other)) {
				*this = std::ranges::subrange(other);
				if constexpr (typename std::allocator_traits<allocator_type>::propagate_on_container_copy_assignment()) {
					this->_allocator = other._allocator;
				}
			}
			return *this;
		}

		constexpr xte::array<item_type, allocator_type>& operator=(xte::array<item_type, allocator_type>&& other) & noexcept {
			if (this != xte::address(other)) {
				this->reset();
				this->_data = xte::exchange(other._data, nullptr);
				this->_size = xte::exchange(other._size, 0);
				this->_capacity = xte::exchange(other._capacity, 0);
				if constexpr (typename std::allocator_traits<allocator_type>::propagate_on_container_move_assignment()) {
					this->_allocator = xte::as_xvalue(other._allocator);
				}
			}
			return *this;
		}

		template<std::ranges::input_range range_type>
		constexpr xte::array<item_type, allocator_type>& operator=(range_type&& range) &
			noexcept(requires(xte::uz n, std::ranges::iterator_t<range_type> iter) {
				{ this->_allocator.allocate(n) } noexcept;
				{ this->_construct(n, xte::iter_move_if_owned<range_type>(iter)) } noexcept; })
			requires (!xte::is_derived_from<range_type, xte::array<item_type, allocator_type>>
				&& requires(xte::uz n, std::ranges::iterator_t<range_type> iter) {
					this->_construct(n, xte::iter_move_if_owned<range_type>(iter)); })
		{
			if constexpr (std::ranges::sized_range<range_type>) {
				if (xte::uz range_size = std::ranges::size(range); range_size <= this->_capacity) {
					auto iter = std::ranges::begin(range);
					for (xte::uz i : std::views::indices(xte::min(this->_size, range_size))) {
						this->_assign(i, xte::iter_move_if_owned<range_type>(iter));
						++iter;
					}
					while (this->_size < range_size) {
						this->_construct(this->_size, xte::iter_move_if_owned<range_type>(iter));
						++this->_size;
						++iter;
					}
					this->truncate(range_size);
					return *this;
				}
			}
			this->reset();
			this->append_range(XTE_FWD(range));
			return *this;
		}

		[[nodiscard]] constexpr auto* data(this auto&& self) noexcept {
			return self._data;
		}

		[[nodiscard]] constexpr xte::uz size() const noexcept {
			return this->_size;
		}

		[[nodiscard]] constexpr xte::uz capacity() const noexcept {
			return this->_capacity;
		}

		[[nodiscard]] constexpr allocator_type get_allocator() const noexcept {
			return this->_allocator;
		}

		[[nodiscard]] friend constexpr auto operator<=>(xte::array<item_type, allocator_type> const& lhs, xte::array<item_type, allocator_type> const& rhs) XTE_RETURNS(
			xte::range_compare(lhs, rhs)
		)

		[[nodiscard]] friend constexpr auto operator==(xte::array<item_type, allocator_type> const& lhs, xte::array<item_type, allocator_type> const& rhs) XTE_RETURNS(
			(lhs._size == rhs._size) && xte::range_equal(lhs, rhs)
		)

		[[nodiscard]] constexpr auto* begin(this auto&& self) noexcept {
			return self._data;
		}

		[[nodiscard]] constexpr item_type const* cbegin() const noexcept {
			return this->begin();
		}

		[[nodiscard]] constexpr auto* end(this auto&& self) noexcept {
			return self._data + self._size;
		}

		[[nodiscard]] constexpr item_type const* cend() const noexcept {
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
			return xte::like<decltype(self)>(self._data[index]);
		}

		[[nodiscard]] constexpr auto&& back(this auto&& self, xte::uz index = 0) noexcept {
			return xte::like<decltype(self)>(self._data[self._size - index - 1]);
		}

		[[nodiscard]] constexpr auto&& operator[](this auto&& self, xte::uz index) noexcept {
			return xte::like<decltype(self)>(self._data[index]);
		}

		[[nodiscard]] constexpr xte::array<item_type, allocator_type> subrange(this auto&& self, xte::uz index, xte::uz size = -1uz) XTE_RETURNS_FIXED(
			(index < self._size) ? xte::array<item_type, allocator_type>(std::from_range, typename[:xte::is_rvalue_ref<decltype(self)> ? ^^xte::owning_subrange<decltype(self.begin())> : ^^std::ranges::subrange<decltype(self.begin())>:](self.begin() + index, self.begin() + index + xte::min(self.size() - index, size))) : xte::array<item_type, allocator_type>()
		)

		constexpr void reset() & noexcept {
			if (this->_data) {
				for (item_type& item : *this) {
					xte::destroy(item);
				}
				this->_allocator.deallocate(this->_data, this->_capacity);
			}
			this->_data = nullptr;
			this->_size = 0;
			this->_capacity = 0;
		}

		constexpr void resize(xte::uz size) &
			noexcept(requires(xte::uz n, item_type item) {
				{ this->_allocator.allocate(n) } noexcept;
				{ this->_construct(n) } noexcept;
				{ this->_construct(n, xte::as_xvalue_if_noex(item)) } noexcept; })
			requires requires(xte::uz n, item_type item) {
				this->_construct(n);
				this->_construct(n, xte::as_xvalue_if_noex(item)); }
		{
			this->reserve_total(size);
			while (this->_size < size) {
				this->append();
			}
			this->truncate(size);
		}

		constexpr void resize(xte::uz size, item_type const& fill) &
			noexcept(requires(xte::uz n, item_type item) {
				{ this->_allocator.allocate(n) } noexcept;
				{ this->_construct(n, fill) } noexcept;
				{ this->_construct(n, xte::as_xvalue_if_noex(item)) } noexcept; })
			requires requires(xte::uz n, item_type item) {
				this->_construct(n, fill);
				this->_construct(n, xte::as_xvalue_if_noex(item)); }
		{
			this->reserve_total(size);
			while (this->_size < size) {
				this->append(fill);
			}
			this->truncate(size);
		}

		constexpr void reserve(xte::uz additional_size) &
			noexcept(requires(xte::uz n, item_type item) {
				{ this->_allocator.allocate(n) } noexcept;
				{ this->_construct(n, xte::as_xvalue_if_noex(item)) } noexcept; })
			requires requires(xte::uz n, item_type item) { this->_construct(n, xte::as_xvalue_if_noex(item)); }
		{
			this->reserve_total(this->_size + additional_size);
		}

		constexpr void reserve_total(xte::uz total_size) &
			noexcept(requires(xte::uz n, item_type item) {
				{ this->_allocator.allocate(n) } noexcept;
				{ this->_construct(n, xte::as_xvalue_if_noex(item)) } noexcept; })
			requires requires(xte::uz n, item_type item) { this->_construct(n, xte::as_xvalue_if_noex(item)); }
		{
			auto old = xte::as_xvalue(*this);
			this->_allocate_at_least(total_size);
			try {
				for (xte::uz i = 0; i < old._size; this->_size = ++i) {
					this->_construct(i, xte::as_xvalue_if_noex(old._data[i]));
				}
			} catch (...) {
				*this = xte::as_xvalue(old);
				throw;
			}
		}

		constexpr auto reserve_and_init(xte::uz additional_size, xte::is_invocable<xte::uz(item_type*, xte::uz)> auto&& op) & XTE_RETURNS(
			(void)this->reserve(additional_size), (this->_size += static_cast<xte::uz>(XTE_FWD(op)(this->_data + this->_size, additional_size)))
		)

		constexpr void shrink_to_fit() &
			noexcept(requires(xte::uz n, item_type item) {
				{ this->_allocator.allocate(n) } noexcept;
				{ this->_construct(n, xte::as_xvalue_if_noex(item)) } noexcept; })
			requires requires(xte::uz n, item_type item) { this->_construct(n, xte::as_xvalue_if_noex(item)); }
		{
			if (!this->_size) {
				this->reset();
				return;
			}
			if (this->_size < this->_capacity) {
				auto old = xte::as_xvalue(*this);
				this->_data = this->_allocator.allocate(old._size);
				this->_capacity = old._size;
				try {
					for (xte::uz i = 0; i < old._size; this->_size = ++i) {
						this->_construct(i, xte::as_xvalue_if_noex(old._data[i]));
					}
				} catch (...) {
					*this = xte::as_xvalue(old);
					throw;
				}
			}
		}

	private:
		constexpr void _insert(xte::uz index, auto&&... args) &
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			requires requires(xte::uz n, item_type item) {
				{ this->_construct(n, XTE_FWD(args)...) } noexcept;
				{ this->_construct(n, xte::as_xvalue_if_noex(item)) } noexcept; }
		{
			if (this->_size == this->_capacity) {
				index = xte::min(index, this->_size);
				auto old = xte::as_xvalue(*this);
				try {
					this->_allocate_at_least(old._size + 1);
					this->_construct(index, XTE_FWD(args)...);
					try {
						for (xte::uz i = 0; i < old._size; this->_size = ++i) {
							this->_construct(i + (index <= i), xte::as_xvalue_if_noex(old._data[i]));
						}
					} catch (...) {
						this->_destroy(index);
						throw;
					}
					++this->_size;
				} catch (...) {
					*this = xte::as_xvalue(old);
					throw;
				}
				return;
			}
			if (this->_size <= index) {
				this->_construct(this->_size++, XTE_FWD(args)...);
				return;
			}
			auto tmp = xte::make<item_type>(XTE_FWD(args)...);
			this->_construct(this->_size, xte::as_xvalue_if_noex(this->back()));
			for (xte::uz i = this->_size++ - 1; i-- > index;) {
				this->_assign(i + 1, xte::as_xvalue_if_noex(this->_data[i]));
			}
			this->_assign(index, xte::as_xvalue_if_noex(tmp));
		}

	public:
		constexpr void insert(xte::uz index) &
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			requires requires(xte::uz n, item_type item) {
				{ this->_construct(n) } noexcept;
				{ this->_construct(n, xte::as_xvalue_if_noex(item)) } noexcept; }
		{
			this->reserve(1);
			if (this->_size <= index) {
				this->_construct(this->_size++);
				return;
			}
			this->_construct(this->_size, xte::as_xvalue_if_noex(this->back()));
			for (xte::uz i = this->_size++ - 1; i-- > index;) {
				this->_assign(i + 1, xte::as_xvalue_if_noex(this->_data[i]));
			}
			this->_assign(index);
		}

		constexpr auto insert(xte::uz index, auto&&... args) & XTE_RETURNS(
			(void)this->_insert(index, XTE_FWD(args)...)
		)

		constexpr auto insert(xte::uz index, item_type const& arg) & XTE_RETURNS(
			(void)this->_insert(index, arg)
		)

		constexpr auto insert(xte::uz index, item_type&& arg) & XTE_RETURNS(
			(void)this->_insert(index, XTE_FWD(arg))
		)

		template<std::ranges::input_range range_type = xte::array<item_type, allocator_type>>
		constexpr void insert_range(xte::uz index, range_type&& range) &
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			requires xte::is_range_noex<range_type>
				&& requires(xte::uz n, item_type item, std::ranges::iterator_t<range_type> iter) {
					{ this->_construct(n, xte::as_xvalue_if_noex(item)) } noexcept;
					{ this->_construct(n, xte::as_xvalue_if_noex(*iter)) } noexcept;
					{ this->_assign(n, xte::as_xvalue_if_noex(item)) } noexcept;
					{ this->_assign(n, xte::as_xvalue_if_noex(*iter)) } noexcept; }
		{
			index = xte::min(index, this->_size);
			xte::uz range_size = 0;
			if constexpr (std::ranges::sized_range<range_type>) {
				range_size = std::ranges::size(range);
				if ((this->_size + range_size) <= this->_capacity) {
					for (xte::uz i = range_size; i-- && ((range_size - i) <= (this->_size - index));) {
						this->_construct(this->_size + i, xte::as_xvalue_if_noex(this->_data[this->_size - range_size + i]));
					}
					for (xte::uz i = this->_size; i-- && (i >= (index + range_size));) {
						this->_assign(i, xte::as_xvalue_if_noex(this->_data[i - range_size]));
					}
					auto iter = std::ranges::begin(range);
					for (xte::uz i = index; (i < this->_size) && ((i - index) < range_size); ++iter) {
						this->_assign(i++, xte::iter_move_if_owned<range_type>(iter));
					}
					for (xte::uz i = this->_size; (i - index) < range_size; ++iter) {
						this->_construct(i++, xte::iter_move_if_owned<range_type>(iter));
					}
					this->_size += range_size;
					return;
				}
			}
			auto old = xte::as_xvalue(*this);
			this->_allocate_at_least(old._size + range_size);
			for (auto&& item : old | std::views::take(index)) {
				this->append(xte::as_xvalue_if_noex(item));
			}
			auto end = std::ranges::end(range);
			for (auto iter = std::ranges::begin(range); iter != end; ++iter) {
				this->append(xte::iter_move_if_owned<range_type>(iter));
			}
			for (auto&& item : old | std::views::drop(index)) {
				this->append(xte::as_xvalue_if_noex(item));
			}
		}

		constexpr void insert_fill(xte::uz index, xte::uz count) &
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			requires requires(xte::uz n, item_type item) {
				{ this->_construct(n) } noexcept;
				{ this->_construct(n, xte::as_xvalue_if_noex(item)) } noexcept;
				{ this->_assign(n) } noexcept;
				{ this->_assign(n, xte::as_xvalue_if_noex(item)) } noexcept; }
		{
			index = xte::min(index, this->_size);
			if ((this->_size + count) <= this->_capacity) {
				for (xte::uz i = count; i-- && ((count - i) <= (this->_size - index));) {
					this->_construct(this->_size + i, xte::as_xvalue_if_noex(this->_data[this->_size - count + i]));
				}
				for (xte::uz i = this->_size; i-- && (i >= (index + count));) {
					this->_assign(i, xte::as_xvalue_if_noex(this->_data[i - count]));
				}
				for (xte::uz i = index; (i < this->_size) && ((i - index) < count);) {
					this->_assign(i++);
				}
				for (xte::uz i = this->_size; (i - index) < count;) {
					this->_construct(i++);
				}
				this->_size += count;
				return;
			}
			auto old = xte::as_xvalue(*this);
			this->_allocate_at_least(old._size + count);
			for (auto&& item : old | std::views::take(index)) {
				this->append(xte::as_xvalue_if_noex(item));
			}
			while (count--) {
				this->append();
			}
			for (auto&& item : old | std::views::drop(index)) {
				this->append(xte::as_xvalue_if_noex(item));
			}
		}

		constexpr void insert_fill(xte::uz index, xte::uz count, item_type const& fill) &
			noexcept(requires(xte::uz n) { { this->_allocator.allocate(n) } noexcept; })
			requires requires(xte::uz n, item_type item) {
				{ this->_construct(n, fill) } noexcept;
				{ this->_construct(n, xte::as_xvalue_if_noex(item)) } noexcept;
				{ this->_assign(n, fill) } noexcept;
				{ this->_assign(n, xte::as_xvalue_if_noex(item)) } noexcept; }
		{
			index = xte::min(index, this->_size);
			if ((this->_size + count) <= this->_capacity) {
				for (xte::uz i = count; i-- && ((count - i) <= (this->_size - index));) {
					this->_construct(this->_size + i, xte::as_xvalue_if_noex(this->_data[this->_size - count + i]));
				}
				for (xte::uz i = this->_size; i-- && (i >= (index + count));) {
					this->_assign(i, xte::as_xvalue_if_noex(this->_data[i - count]));
				}
				for (xte::uz i = index; (i < this->_size) && ((i - index) < count);) {
					this->_assign(i++, fill);
				}
				for (xte::uz i = this->_size; (i - index) < count;) {
					this->_construct(i++, fill);
				}
				this->_size += count;
				return;
			}
			auto old = xte::as_xvalue(*this);
			this->_allocate_at_least(old._size + count);
			for (auto&& item : old | std::views::take(index)) {
				this->append(xte::as_xvalue_if_noex(item));
			}
			while (count--) {
				this->append(fill);
			}
			for (auto&& item : old | std::views::drop(index)) {
				this->append(xte::as_xvalue_if_noex(item));
			}
		}

		constexpr auto insert_fill(xte::uz index, xte::uz count, item_type&& fill) & XTE_RETURNS(
			(void)this->insert_fill(index, count, xte::as_const(fill))
		)

		constexpr auto insert_fill(xte::uz index, xte::uz count, auto&&... args) & XTE_RETURNS(
			(void)this->insert_fill(index, count, xte::as_const(xte::as_lvalue(xte::make<item_type>(XTE_FWD(args)...))))
		)

		constexpr void erase(xte::uz index, xte::uz count = 1) & noexcept
			requires requires(xte::uz n, item_type item) { { this->_assign(n, xte::as_xvalue_if_noex(item)) } noexcept; }
		{
			if (index < this->_size) {
				count = xte::min(count, this->_size - index);
				this->_size -= count;
				for (xte::uz i = index; i < this->_size; ++i) {
					this->_assign(i, xte::as_xvalue_if_noex(this->_data[i + count]));
				}
				for (xte::uz i : std::views::indices(count)) {
					this->_destroy(this->_size + i);
				}
			}
		}

		constexpr auto append(auto&&... args) & XTE_RETURNS(
			(void)this->insert(this->_size, XTE_FWD(args)...)
		)

		constexpr auto append(item_type const& arg) & XTE_RETURNS(
			(void)this->insert(this->_size, arg)
		)

		constexpr auto append(item_type&& arg) & XTE_RETURNS(
			(void)this->insert(this->_size, xte::as_xvalue(arg))
		)

		template<std::ranges::input_range range_type = xte::array<item_type, allocator_type>>
		constexpr auto append_range(range_type&& range) & XTE_RETURNS(
			(void)this->insert_range(this->_size, XTE_FWD(range))
		)

		constexpr void append_fill(xte::uz count) &
			noexcept(requires(xte::uz n, item_type item) {
				{ this->_allocator.allocate(n) } noexcept;
				{ this->_construct(n) } noexcept;
				{ this->_construct(n, xte::as_xvalue_if_noex(item)) } noexcept; })
			requires requires(xte::uz n, item_type item) {
				this->_construct(n);
				this->_construct(n, xte::as_xvalue_if_noex(item)); }
		{
			this->reserve(count);
			while (count--) {
				this->_construct(this->_size);
				++this->_size;
			}
		}

		constexpr void append_fill(xte::uz count, item_type const& fill) &
			noexcept(requires(xte::uz n, item_type item) {
				{ this->_allocator.allocate(n) } noexcept;
				{ this->_construct(n, fill) } noexcept;
				{ this->_construct(n, xte::as_xvalue_if_noex(item)) } noexcept; })
			requires requires(xte::uz n, item_type item) {
				this->_construct(n, fill);
				this->_construct(n, xte::as_xvalue_if_noex(item)); }
		{
			this->reserve(count);
			while (count--) {
				this->_construct(this->_size, fill);
				++this->_size;
			}
		}

		constexpr item_type pop_back() &
			noexcept(requires(item_type item) { { item_type(xte::as_xvalue_if_noex(item)) } noexcept; })
			requires requires(item_type item) { item_type(xte::as_xvalue_if_noex(item)); }
		{
			auto last = item_type(xte::as_xvalue_if_noex(this->back()));
			xte::destroy(this->_data[--this->_size]);
			return last;
		}

		constexpr void truncate(xte::uz size) & noexcept {
			while (this->_size > size) {
				xte::destroy(this->_data[--this->_size]);
			}
		}

		[[nodiscard]] friend constexpr auto operator+(xte::array<item_type, allocator_type> lhs, auto&& rhs) XTE_RETURNS(
			auto(xte::as_xvalue(lhs += XTE_FWD(rhs)))
		)

		[[nodiscard]] friend constexpr auto operator+(xte::req_not<[]<xte::is_derived_from<xte::array<item_type, allocator_type>>>{}> auto&& lhs, xte::array<item_type, allocator_type> rhs) XTE_RETURNS(
			rhs.insert_range(0, XTE_FWD(lhs)),
			auto(xte::as_xvalue(rhs))
		)

		constexpr auto operator+=(auto&& rhs) XTE_RETURNS(
			this->append_range(XTE_FWD(rhs)),
			*this
		)
	};

	template<typename item_type, typename... types>
	array(item_type&&, types&&...) -> array<std::common_type_t<item_type, types...>>;
}

#endif
