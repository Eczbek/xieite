#include <xte/approx_equal.hpp>
#include <xte/detect/compiler.hpp>
#include <xte/detect/feature.hpp>
#include <xte/math/serialize.hpp>
#include <xte/meta/meta.hpp>
#include <meta>

static_assert(xte::meta::name_of(^^void) == "void");
static_assert(xte::meta::name_of(^^bool) == "bool");
static_assert(xte::meta::name_of(^^unsigned char) == "unsigned char");
static_assert(xte::meta::name_of(^^signed char) == "signed char");
static_assert(xte::meta::name_of(^^unsigned short) == "unsigned short");
static_assert(xte::meta::name_of(^^short) == "short");
static_assert(xte::meta::name_of(^^unsigned int) == "unsigned int");
static_assert(xte::meta::name_of(^^int) == "int");
static_assert(xte::meta::name_of(^^unsigned long) == "unsigned long");
static_assert(xte::meta::name_of(^^long) == "long");
static_assert(xte::meta::name_of(^^unsigned long long) == "unsigned long long");
static_assert(xte::meta::name_of(^^long long) == "long long");
static_assert(xte::meta::name_of(^^char) == "char");
static_assert(xte::meta::name_of(^^wchar_t) == "wchar_t");
static_assert(xte::meta::name_of(^^char8_t) == "char8_t");
static_assert(xte::meta::name_of(^^char16_t) == "char16_t");
static_assert(xte::meta::name_of(^^char32_t) == "char32_t");
static_assert(xte::meta::name_of(^^float) == "float");
static_assert(xte::meta::name_of(^^double) == "double");
static_assert(xte::meta::name_of(^^long double) == "long double");
static_assert(xte::meta::name_of(^^decltype(nullptr)) == "std::nullptr_t");
static_assert(xte::meta::name_of(^^decltype(^^::)) == "std::meta::info");
#ifdef XTE_HAS_FLOAT16
static_assert(xte::meta::name_of(^^decltype(0.0f16)) == "std::float16_t");
#endif
#ifdef XTE_HAS_FLOAT32
static_assert(xte::meta::name_of(^^decltype(0.0f32)) == "std::float32_t");
#endif
#ifdef XTE_HAS_FLOAT64
static_assert(xte::meta::name_of(^^decltype(0.0f64)) == "std::float64_t");
#endif
#ifdef XTE_HAS_FLOAT128
static_assert(xte::meta::name_of(^^decltype(0.0f128)) == "std::float128_t");
#endif
#ifdef XTE_HAS_BFLOAT16
static_assert(xte::meta::name_of(^^decltype(0.0bf16)) == "std::bfloat16_t");
#endif
#ifdef XTE_COMPILER_GCC
static_assert(xte::meta::name_of(__extension__ ^^unsigned __int128) == "unsigned __int128");
#endif

struct named {};
static_assert(xte::meta::name_of(^^named) == "named");

struct {} unnamed;
static_assert(xte::meta::name_of(^^decltype(unnamed)) == "<unnamed>");

static_assert(xte::meta::name_of(^^decltype([] {})) == "<lambda>");
static_assert(xte::meta::name_of(^^decltype([] {})) == "<lambda>");
static_assert(xte::meta::name_of(^^decltype([x = 0] {})) == "<lambda>");
static_assert(xte::meta::name_of(^^decltype([] mutable {})) == "<lambda>");
static_assert(xte::meta::name_of(^^decltype([] static {})) == "<lambda>");
static_assert(xte::meta::name_of(^^decltype([](int) {})) == "<lambda>");
static_assert(xte::meta::name_of(^^decltype([](...) static {})) == "<lambda>");
static_assert(xte::meta::name_of(^^decltype([](auto) {})) == "<lambda>");
static_assert(xte::meta::name_of(^^decltype([](this auto) {})) == "<lambda>");
static_assert(xte::meta::name_of(^^decltype([x = std::make_unique<int>()] {})) == "<lambda>");

struct A {};

static_assert(xte::meta::name_of(^^int&) == "int&");
static_assert(xte::meta::name_of(^^int&&) == "int&&");
static_assert(xte::meta::name_of(^^int[]) == "int[]");
static_assert(xte::meta::name_of(^^int[123]) == "int[123]");
static_assert(xte::meta::name_of(^^int[1][2]) == "int[1][2]");
static_assert(xte::meta::name_of(^^int(&)[]) == "int(&)[]");
static_assert(xte::meta::name_of(^^int const) == "int const");
static_assert(xte::meta::name_of(^^int volatile) == "int volatile");
static_assert(xte::meta::name_of(^^int const volatile) == "int const volatile");
static_assert(xte::meta::name_of(^^int const[]) == "int const[]");
static_assert(xte::meta::name_of(^^int const(&)[]) == "int const(&)[]");
static_assert(xte::meta::name_of(^^int***) == "int***");
static_assert(xte::meta::name_of(^^int* const* volatile* const volatile&) == "int* const* volatile* const volatile&");
static_assert(xte::meta::name_of(^^int A::* const) == "int A::* const");
static_assert(xte::meta::name_of(^^int(* const)(int, int, ...)) == "int(* const)(int, int, ...)");
static_assert(xte::meta::name_of(^^int(A::*)(int)) == "int(A::*)(int)");
static_assert(xte::meta::name_of(^^int(*[])()) == "int(*[])()");
static_assert(xte::meta::name_of(^^int(*(*)[10])()) == "int(*(*)[10])()");

namespace ns {
	void func() {
		struct S {};
		static_assert(xte::meta::name_of(^^S) == "ns::func()::S");
	}
}

template<auto...> struct tmpl {
	template<int> void f(...) noexcept {
		struct T {};
		static_assert(xte::meta::name_of(^^T) == "tmpl<>::f<0>(...)::T");
		static_assert(xte::meta::name_of(parent_of(^^T)) == "void tmpl<>::f<0>(...) noexcept");
		static_assert(xte::meta::name_of(template_of(parent_of(^^T))) == "tmpl<>::f<...>");
	}
};
template<int> void func_tmpl();
namespace ns {
	namespace {
		struct T {
			auto f() const volatile&& noexcept {
				struct {} _;
				return _;
			}
		};
	}
}
template<char...> void operator""_literal() {
	struct T {};
	static_assert(xte::meta::name_of(^^T) == "operator\"\"_literal<'1', '2', '3'>()::T");
	static_assert(xte::meta::name_of(parent_of(^^T)) == "void operator\"\"_literal<'1', '2', '3'>()");
	static_assert(xte::meta::name_of(template_of(parent_of(^^T))) == "operator\"\"_literal<...>");
}
struct conv {
	template<typename T> operator T() {
		struct U {};
		static_assert(xte::meta::name_of(^^U) == "conv::operator <ns::<anonymous>::T::f() const volatile&&::<unnamed>>()::U");
		static_assert(xte::meta::name_of(parent_of(^^U)) == "conv::operator <ns::<anonymous>::T::f() const volatile&&::<unnamed>>()");
		static_assert(xte::meta::name_of(template_of(parent_of(^^U))) == "conv::operator <...>");
		return {};
	}
};
struct conv_conv {
	operator int() {
		struct inner {
			operator int() {
				struct hidden {};
				static_assert(xte::meta::name_of(^^hidden) == "conv_conv::operator int()::inner::operator int()::hidden");
				return 0;
			}
		};
		return static_cast<int>(inner());
	}
};
struct special {
	template<int = 0> special() {
		struct ctor {};
		static_assert(xte::meta::name_of(^^ctor) == "special::special<0>()::ctor");
		static_assert(xte::meta::name_of(parent_of(^^ctor)) == "special::special<0>()");
		static_assert(xte::meta::name_of(template_of(parent_of(^^ctor))) == "special::special<...>");
	}
	~special() {
		struct dtor {};
		static_assert(xte::meta::name_of(^^dtor) == "special::~special()::dtor");
		static_assert(xte::meta::name_of(parent_of(^^dtor)) == "special::~special() noexcept");
	}
};
template<typename T> void operator+(T, T) noexcept {
	struct add {};
	static_assert(xte::meta::name_of(^^add) == "operator+<main()::add>(main()::add, main()::add)::add");
	static_assert(xte::meta::name_of(parent_of(^^add)) == "void operator+<main()::add>(main()::add, main()::add) noexcept");
	static_assert(xte::meta::name_of(template_of(parent_of(^^add))) == "operator+<...>");
}
enum struct E {
	value = 1
};
struct obj {
	int x;
	int y[3];
};
struct arr {
	int a[2][2];
};
static_assert(xte::meta::name_of(^^tmpl) == "tmpl<...>");
static_assert(xte::meta::name_of(^^tmpl<>) == "tmpl<>");
static_assert(xte::meta::name_of(^^tmpl<true, (tmpl<-5>()), 'h', '\t', '\0'>) == "tmpl<true, tmpl<-5>{}, 'h', '\\t', '\\x0'>");
static_assert(xte::meta::name_of(^^func_tmpl) == "func_tmpl<...>");
static_assert(xte::meta::name_of(^^func_tmpl<0>) == "void func_tmpl<0>()");
static_assert(xte::meta::name_of(^^E) == "E");
static_assert(xte::meta::name_of(^^E::value) == "E::value");
static_assert(xte::meta::name_of(^^::) == "::");
static_assert(xte::meta::name_of(std::meta::reflect_constant(nullptr)) == "nullptr");
static_assert(xte::meta::name_of(std::meta::reflect_constant(42)) == "42");
static_assert(xte::meta::name_of(std::meta::reflect_constant('a')) == "'a'");
static_assert(xte::approx_equal(xte::parse_number<double>(xte::meta::name_of(std::meta::reflect_constant(3.14159))), 3.14159));
static_assert(xte::meta::name_of(std::meta::reflect_constant(obj(0, {1,2,3}))) == "obj{.x=0, .y={1, 2, 3}}");
static_assert(xte::meta::name_of(std::meta::reflect_constant(arr({ { 1, 2 }, { 3, 4 } }))) == "arr{.a={{1, 2}, {3, 4}}}");
static_assert(xte::meta::name_of(std::meta::reflect_constant(^^int)) == "^^int");
static_assert(xte::meta::name_of(std::meta::reflect_constant(^^::)) == "^^::");
static_assert(xte::meta::name_of(std::meta::reflect_constant(std::meta::reflect_constant(std::meta::reflect_constant(42)))) == "^^(^^42)");
static_assert(xte::meta::name_of(std::meta::reflect_constant(E::value)) == "E::value");
static_assert(xte::meta::name_of(std::meta::reflect_constant(static_cast<E>(1))) == "E::value");
static_assert(xte::meta::name_of(std::meta::reflect_constant(static_cast<E>(2))) == "E{2}");
int main() {
	tmpl<>().template f<0>();
	123_literal;
	static_cast<decltype(ns::T().f())>(conv());
	static_assert(xte::meta::name_of(^^decltype(([] { return []{}; })())) == "main()::<lambda>::operator()() const::<lambda>");
	struct add {}; add() + add();
}

namespace n {
	int a;
	template<int> int b;
	int f();
	template<int> int g();
	constexpr auto x = [] {};
}
static_assert(xte::meta::name_of(^^n::a) == "n::a");
static_assert(xte::meta::name_of(^^decltype(n::a)) == "int");
static_assert(xte::meta::name_of(^^n::b) == "n::b<...>");
static_assert(xte::meta::name_of(^^n::b<0>) == "n::b<0>");
static_assert(xte::meta::name_of(^^n::f) == "int n::f()");
static_assert(xte::meta::name_of(^^decltype(n::f)) == "int()");
static_assert(xte::meta::name_of(^^n::g) == "n::g<...>");
static_assert(xte::meta::name_of(^^n::g<0>) == "int n::g<0>()");
static_assert(xte::meta::name_of(^^n::x) == "n::x");
static_assert(xte::meta::name_of(^^decltype(n::x)) == "n::<lambda> const");

using func_type = int();
struct func_ptr_cast {
	operator func_type*();
};
static_assert(xte::meta::name_of(^^func_ptr_cast::operator func_type*) == "func_ptr_cast::operator [:^^int():]*()");

template<typename T> concept Concept = true;
static_assert(xte::meta::name_of(^^Concept) == "Concept<...>");

struct [[=42]] S {};
static_assert(xte::meta::name_of(std::meta::annotations_of(^^S)[0]) == "[[=42]]");

template<int> using Alias = int;
static_assert(xte::meta::name_of(^^Alias) == "Alias<...>");
static_assert(xte::meta::name_of(^^Alias<0>) == "int");

struct members {
	int x;
	int f();
};
static_assert(xte::meta::name_of(std::meta::reflect_constant(&members::x)) == "&members::x");
static_assert(xte::meta::name_of(std::meta::reflect_constant(&members::f)) == "&members::f");

int(*return_fptr())();
static_assert(xte::meta::name_of(^^return_fptr) == "[:^^int():]* return_fptr()");
