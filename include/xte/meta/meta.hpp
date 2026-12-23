#ifndef DETAIL_XTE_HEADER_META_META
#	define DETAIL_XTE_HEADER_META_META
#
#	include "../abs.hpp"
#	include "../aliases.hpp"
#	include "../class_traits.hpp"
#	include "../detect/feature.hpp"
#	include "../escape.hpp"
#	include "../fundamental_traits.hpp"
#	include "../math/serialize.hpp"
#	include "../meta/state.hpp"
#	include "../meta/type.hpp"
#	include "../string.hpp"
#	include "../string_view.hpp"
#	include <algorithm>
#	include <meta>
#	include <ranges>
#	include <utility>
#	include <vector>

namespace xte::meta {
	[[nodiscard]] consteval std::meta::info type_of(std::meta::info info) noexcept(false) {
		auto raw = std::meta::dealias(info);
		return std::meta::is_type(raw) ? raw : std::meta::type_of(raw);
	}

	[[nodiscard]] consteval std::meta::info class_type_of(std::meta::info info) noexcept(false) {
		if (!std::meta::is_type(info)) {
			info = std::meta::type_of(info);
		}
		if (!std::meta::can_substitute(^^xte::class_type_of, { info })) {
			throw std::meta::exception("reflection does not represent member pointer or member pointer type", info);
		}
		return std::meta::dealias(std::meta::substitute(^^xte::class_type_of, { info }));
	};

	[[nodiscard]] consteval std::meta::info member_type_of(std::meta::info info) noexcept(false) {
		if (!std::meta::is_type(info)) {
			info = std::meta::type_of(info);
		}
		if (!std::meta::can_substitute(^^xte::member_type_of, { info })) {
			throw std::meta::exception("reflection does not represent member pointer or member pointer type", info);
		}
		return std::meta::dealias(std::meta::substitute(^^xte::member_type_of, { info }));
	};

	[[nodiscard]] consteval bool is_complete_class_type(std::meta::info info) noexcept {
		auto type = std::meta::dealias(info);
		return std::meta::is_type(type) && std::meta::is_class_type(type) && std::meta::is_complete_type(type);
	};

	[[nodiscard]] consteval std::vector<std::meta::info> members_of(std::meta::info info, std::meta::access_context ctx = std::meta::access_context::current()) noexcept(false) {
		if (xte::meta::is_complete_class_type(info)) {
			return std::meta::members_of(info, ctx);
		}
		return {};
	};

	[[nodiscard]] consteval std::vector<std::meta::info> nonstatic_data_members_of(std::meta::info info, std::meta::access_context ctx = std::meta::access_context::current()) noexcept(false) {
		if (xte::meta::is_complete_class_type(info)) {
			return std::meta::nonstatic_data_members_of(info, ctx);
		}
		return {};
	};

	[[nodiscard]] consteval std::vector<std::meta::info> bases_of(std::meta::info info, std::meta::access_context ctx = std::meta::access_context::current()) noexcept {
		if (xte::meta::is_complete_class_type(info)) {
			return std::meta::bases_of(info, ctx);
		}
		return {};
	};

	[[nodiscard]] consteval std::meta::info add_array(std::meta::info type, xte::uz size) noexcept(false) {
		return std::meta::dealias(std::meta::substitute(^^xte::add_array, { type, std::meta::reflect_constant(size) }));
	};

	[[nodiscard]] consteval std::meta::info add_unsized_array(std::meta::info type) noexcept(false) {
		return std::meta::dealias(std::meta::substitute(^^xte::add_unsized_array, { type }));
	};

	[[nodiscard]] consteval std::meta::info return_type_of(std::meta::info info) noexcept(false) {
		if (!std::meta::is_type(info)) {
			info = std::meta::type_of(info);
		}
		if (std::meta::is_member_function_pointer_type(info)) {
			info = xte::meta::member_type_of(info);
		}
		return std::meta::return_type_of(info);
	}

	consteval bool has_reserved_identifier(std::meta::info info) noexcept {
		if (!std::meta::has_identifier(info)) {
			return false;
		}
		xte::string_view name = std::meta::identifier_of(info);
		return ((name[0] == '_')
				&& (!std::meta::has_parent(info)
					|| std::meta::is_namespace(std::meta::parent_of(info))
					|| ((name.size() > 1)
						&& xte::string_view("ABCDEFGHIJKLMNOPQRSTUVWXYZ").contains(name[1]))))
			|| name.contains("__");
	}

	consteval bool is_closure_type(std::meta::info info) noexcept {
		static constexpr auto ctx = std::meta::access_context::unchecked();
		if (!std::meta::is_class_type(info)
			|| std::meta::is_aggregate_type(info)
			|| (std::meta::bases_of(info, ctx).size() > 0)
			|| std::meta::is_final(info))
		{
			return false;
		}
#	ifdef __clang__
		return std::meta::extract<xte::type<bool()>*>(std::meta::substitute(
			^^decltype([]<typename _> static {
				xte::string_view name = __PRETTY_FUNCTION__;
				return name.substr(name.find("= ") + 2).starts_with("(lambda ");
			})::operator(),
			{ info }
		))();
#	elifdef __GNUC__
		return !std::meta::has_template_arguments(info)
			&& std::meta::extract<xte::type<bool()>*>(std::meta::substitute(
				^^decltype([]<typename> static {
					return xte::string_view(__PRETTY_FUNCTION__).ends_with(")>]");
				})::operator(),
				{ info }
			))();
#	else
		bool found_call_op = false;
		bool deleted_copy_assign = true;
		bool found_move_assign = false;
		for (std::meta::info member_info : std::meta::members_of(info, ctx)) {
			if (std::meta::is_copy_assignment(member_info)) {
				if (!std::meta::is_deleted(member_info)) {
					deleted_copy_assign = false;
				}
			} else if (std::meta::is_move_assignment(member_info)) {
				found_move_assign = true;
			} else if (!std::meta::is_default_constructor(member_info)
				&& !std::meta::is_copy_constructor(member_info)
				&& !std::meta::is_move_constructor(member_info)
				&& !std::meta::is_destructor(member_info))
			{
				if ((std::meta::is_operator_function(member_info)
						|| std::meta::is_operator_function_template(member_info))
					&& (std::meta::operator_of(member_info) == std::meta::op_parentheses))
				{
					if (found_call_op) {
						return false;
					}
					found_call_op = true;
					if (!std::meta::is_public(member_info)) {
						return false;
					}
					if (std::meta::is_default_constructible_type(info)
						&& !std::meta::is_template(member_info)
						&& (!std::meta::parameters_of(member_info).size()
							|| !std::meta::is_explicit_object_parameter(std::meta::parameters_of(member_info)[0]))
#		if defined(__GNUC__) || defined(__clang__)
						&& !(std::meta::is_static_member(member_info)
							|| !std::meta::is_vararg_function(member_info)) // unimplemented
#		endif
						&& !std::meta::extract<xte::type<bool()>*>(std::meta::substitute(
						^^decltype([]<typename closure_type, typename func_type> static -> bool {
							using func_ptr_type = xte::drop_cvref_func<func_type>*;
							return requires([:^^int(func_ptr_type) noexcept:]& f) {
								{ f(std::declval<closure_type>()) } noexcept;
								{ f(std::declval<closure_type const>()) } noexcept;
								{ f(std::declval<closure_type&>()) } noexcept;
								{ f(std::declval<closure_type const&>()) } noexcept;
								{ +std::declval<closure_type>() } noexcept -> std::same_as<func_ptr_type>;
								{ +std::declval<closure_type const>() } noexcept -> std::same_as<func_ptr_type>;
								{ +std::declval<closure_type&>() } noexcept -> std::same_as<func_ptr_type>;
								{ +std::declval<closure_type const&>() } noexcept -> std::same_as<func_ptr_type>;
							};
						})::operator(),
						{ std::meta::remove_cvref(info), std::meta::type_of(member_info) }
					))()) {
						return false;
					}
				} else if (std::meta::is_conversion_function_template(member_info)) {
					return false;
				} else if (std::meta::is_private(member_info)) {
					if (std::meta::is_nonstatic_data_member(member_info)
						&& std::meta::is_rvalue_reference_type(std::meta::type_of(member_info)))
					{
						return false;
					}
				} else if (std::meta::has_identifier(member_info)
					&& !xte::meta::has_reserved_identifier(member_info))
				{
					return false;
				}
				continue;
			}
			if (!std::meta::is_defaulted(member_info)) {
				return false;
			}
		}
		return deleted_copy_assign != found_move_assign;
#	endif
	}

	consteval xte::string_view name_of(std::meta::info info) noexcept {
		struct name_of {
			static consteval xte::string targs_of(std::meta::info inst_info) noexcept {
				xte::string targ_names;
				for (std::meta::info targ_info : std::meta::template_arguments_of(inst_info)) {
					if (targ_names.size()) {
						targ_names += ", ";
					}
					targ_names += xte::meta::name_of(targ_info);
				}
				return "<" + targ_names + ">";
			}
			static consteval xte::string parms_of(std::meta::info func_info) noexcept {
				xte::string parm_names;
				for (std::meta::info parm_info : std::meta::parameters_of(func_info)) {
					if (parm_names.size()) {
						parm_names += ", ";
					}
					parm_names += name_of::type(xte::meta::type_of(parm_info));
				}
				if (std::meta::is_vararg_function(func_info)) {
					if (parm_names.size()) {
						parm_names += ", ";
					}
					parm_names += "...";
				}
				return "(" + parm_names + ")";
			}
			static consteval xte::string quals_of(std::meta::info func_info) noexcept {
				xte::string qual_names;
				if (std::meta::is_const(func_info)) {
					qual_names += " const";
				}
				if (std::meta::is_volatile(func_info)) {
					qual_names += " volatile";
				}
				xte::string ref_name;
				if (std::meta::is_lvalue_reference_qualified(func_info)) {
					ref_name = "&";
				} else if (std::meta::is_rvalue_reference_qualified(func_info)) {
					ref_name = "&&";
				}
				if (!qual_names.size() && ref_name.size()) {
					qual_names += " ";
				}
				return qual_names + ref_name;
			}
			static consteval xte::string func(std::meta::info func_info) noexcept {
				std::meta::info class_info = std::meta::has_parent(func_info) ? std::meta::parent_of(func_info) : ^^::;
				if (std::meta::has_template_arguments(class_info)) {
					class_info = std::meta::template_of(class_info);
				}
				xte::string targ_names;
				xte::string parm_names;
				xte::string qual_names;
				bool is_template = std::meta::is_template(func_info);
				if (!is_template) {
					parm_names = name_of::parms_of(func_info);
					qual_names = name_of::quals_of(func_info);
				}
				if (std::meta::has_template_arguments(func_info)) {
					targ_names = name_of::targs_of(func_info);
					func_info = std::meta::template_of(func_info);
				}
				xte::string func_name;
				if (std::meta::is_constructor(func_info) || std::meta::is_constructor_template(func_info)) {
					func_name = std::meta::has_identifier(class_info) ? xte::string(std::meta::identifier_of(class_info)) : "<constructor>";
				} else if (std::meta::is_destructor(func_info)) {
					func_name = std::meta::has_identifier(class_info) ? ("~" + xte::string(std::meta::identifier_of(class_info))) : "<destructor>";
				} else if (std::meta::is_conversion_function(func_info)) {
					std::meta::info return_type_info = std::meta::return_type_of(func_info);
					xte::string simple_type_name;
					if (std::meta::is_lvalue_reference_type(return_type_info)) {
						simple_type_name = "&";
					} else if (std::meta::is_rvalue_reference_type(return_type_info)) {
						simple_type_name = "&&";
					}
					return_type_info = std::meta::remove_reference(return_type_info);
					while (true) {
						if (std::meta::is_array_type(return_type_info) || std::meta::is_function_type(return_type_info)) {
							simple_type_name.prepend("[:^^" + name_of::type(return_type_info) + ":]");
							break;
						}
						if (std::meta::is_volatile_type(return_type_info)) {
							simple_type_name.prepend(" volatile");
							return_type_info = std::meta::remove_volatile(return_type_info);
							continue;
						}
						if (std::meta::is_const_type(return_type_info)) {
							simple_type_name.prepend(" const");
							return_type_info = std::meta::remove_const(return_type_info);
							continue;
						}
						if (std::meta::is_pointer_type(return_type_info)) {
							simple_type_name.prepend("*");
							return_type_info = std::meta::remove_pointer(return_type_info);
							continue;
						}
						if (std::meta::is_member_pointer_type(return_type_info)) {
							simple_type_name.prepend(name_of::type(xte::meta::class_type_of(return_type_info)) + "::*");
							return_type_info = std::meta::dealias(xte::meta::member_type_of(return_type_info));
							if (!std::meta::is_function_type(return_type_info)) {
								simple_type_name.prepend(" ");
							}
							continue;
						}
						simple_type_name.prepend(name_of::type(return_type_info));
						break;
					}
					func_name = "operator " + simple_type_name;
				} else if (std::meta::is_conversion_function_template(func_info)) {
					func_name = "operator ";
				} else if (std::meta::is_operator_function(func_info) || std::meta::is_operator_function_template(func_info)) {
					auto op = std::meta::operator_of(func_info);
					func_name = "operator";
					switch (op) {
						case std::meta::op_new:
						case std::meta::op_delete:
						case std::meta::op_array_new:
						case std::meta::op_array_delete:
						case std::meta::op_co_await:
							func_name += " ";
						default:;
					}
					func_name += std::meta::symbol_of(op);
				} else if (std::meta::is_literal_operator(func_info) || std::meta::is_literal_operator_template(func_info)) {
					func_name = "operator\"\"" + xte::string(std::meta::identifier_of(func_info));
				} else {
					func_name = std::meta::identifier_of(func_info);
				}
				if (is_template) {
					func_name += "<...>";
				} else {
					func_name += targ_names + parm_names + qual_names;
				}
				return name_of::scope_of(func_info) + func_name;
			}
			static consteval xte::string type(std::meta::info type_info) noexcept {
				xte::string extent_name;
				if (std::meta::is_lvalue_reference_type(type_info)) {
					extent_name = "&";
				} else if (std::meta::is_rvalue_reference_type(type_info)) {
					extent_name = "&&";
				}
				type_info = std::meta::remove_reference(type_info);
				while (true) {
					if (std::meta::is_array_type(type_info)) {
						if (extent_name.size() && (extent_name.back() != ']')) {
							extent_name = "(" + extent_name + ")";
						}
						extent_name += "[";
						if (std::meta::is_bounded_array_type(type_info)) {
							extent_name += xte::stringify_number(std::meta::extent(type_info));
						}
						extent_name += "]";
						type_info = std::meta::remove_extent(type_info);
						continue;
					}
					if (std::meta::is_volatile_type(type_info)) {
						extent_name.prepend(" volatile");
						type_info = std::meta::remove_volatile(type_info);
						continue;
					}
					if (std::meta::is_const_type(type_info)) {
						extent_name.prepend(" const");
						type_info = std::meta::remove_const(type_info);
						continue;
					}
					if (std::meta::is_pointer_type(type_info)) {
						extent_name.prepend("*");
						type_info = std::meta::remove_pointer(type_info);
						continue;
					}
					if (std::meta::is_member_pointer_type(type_info)) {
						extent_name.prepend(name_of::type(xte::meta::class_type_of(type_info)) + "::*");
						type_info = std::meta::dealias(xte::meta::member_type_of(type_info));
						if (!std::meta::is_function_type(type_info)) {
							extent_name.prepend(" ");
						}
						continue;
					}
					if (std::meta::is_function_type(type_info)) {
						if (extent_name.size()) {
							extent_name = "(" + extent_name + ")";
						}
						extent_name += name_of::parms_of(type_info);
						type_info = std::meta::return_type_of(type_info);
						continue;
					}
					break;
				}
				return ([&] -> xte::string {
					if (std::meta::has_template_arguments(type_info)) {
						return xte::string(std::meta::identifier_of(std::meta::template_of(type_info))) + name_of::targs_of(type_info);
					}
					if (std::meta::has_identifier(type_info)) {
						return name_of::scope_of(type_info) + std::meta::identifier_of(type_info);
					}
					if (type_info == ^^void) {
						return "void";
					}
					if (type_info == ^^bool) {
						return "bool";
					}
					if (type_info == ^^unsigned char) {
						return "unsigned char";
					}
					if (type_info == ^^signed char) {
						return "signed char";
					}
					if (type_info == ^^unsigned short) {
						return "unsigned short";
					}
					if (type_info == ^^short) {
						return "short";
					}
					if (type_info == ^^unsigned int) {
						return "unsigned int";
					}
					if (type_info == ^^int) {
						return "int";
					}
					if (type_info == ^^unsigned long) {
						return "unsigned long";
					}
					if (type_info == ^^long) {
						return "long";
					}
					if (type_info == ^^unsigned long long) {
						return "unsigned long long";
					}
					if (type_info == ^^long long) {
						return "long long";
					}
					if (type_info == ^^char) {
						return "char";
					}
					if (type_info == ^^wchar_t) {
						return "wchar_t";
					}
					if (type_info == ^^char8_t) {
						return "char8_t";
					}
					if (type_info == ^^char16_t) {
						return "char16_t";
					}
					if (type_info == ^^char32_t) {
						return "char32_t";
					}
					if (type_info == std::meta::dealias(^^xte::uz)) {
						return "std::size_t";
					}
					if (type_info == std::meta::dealias(^^xte::iz)) {
						return "std::make_signed_t<std::size_t>";
					}
					if (type_info == std::meta::dealias(^^xte::uptrdiff)) {
						return "std::make_unsigned_t<std::ptrdiff_t>";
					}
					if (type_info == std::meta::dealias(^^xte::iptrdiff)) {
						return "std::ptrdiff_t";
					}
					if (type_info == std::meta::dealias(^^xte::umax)) {
						return "std::uintmax_t";
					}
					if (type_info == std::meta::dealias(^^xte::imax)) {
						return "std::intmax_t";
					}
#	if XTE_HAS_INTPTR
					if (type_info == std::meta::dealias(^^xte::uptr)) {
						return "std::uintptr_t";
					}
					if (type_info == std::meta::dealias(^^xte::iptr)) {
						return "std::intptr_t";
					}
#	endif
#	if XTE_HAS_INT8
					if (type_info == std::meta::dealias(^^xte::u8)) {
						return "std::uint8_t";
					}
					if (type_info == std::meta::dealias(^^xte::i8)) {
						return "std::int8_t";
					}
#	endif
#	if XTE_HAS_INT16
					if (type_info == std::meta::dealias(^^xte::u16)) {
						return "std::uint16_t";
					}
					if (type_info == std::meta::dealias(^^xte::i16)) {
						return "std::int16_t";
					}
#	endif
#	if XTE_HAS_INT32
					if (type_info == std::meta::dealias(^^xte::u32)) {
						return "std::uint32_t";
					}
					if (type_info == std::meta::dealias(^^xte::i32)) {
						return "std::int32_t";
					}
#	endif
#	if XTE_HAS_INT64
					if (type_info == std::meta::dealias(^^xte::u64)) {
						return "std::uint64_t";
					}
					if (type_info == std::meta::dealias(^^xte::i64)) {
						return "std::int64_t";
					}
#	endif
					if (type_info == ^^float) {
						return "float";
					}
					if (type_info == ^^double) {
						return "double";
					}
					if (type_info == ^^long double) {
						return "long double";
					}
#	if XTE_HAS_FLOAT16
					if (type_info == ^^decltype(0.0f16)) {
						return "std::float16_t";
					}
#	endif
#	if XTE_HAS_FLOAT32
					if (type_info == ^^decltype(0.0f32)) {
						return "std::float32_t";
					}
#	endif
#	if XTE_HAS_FLOAT64
					if (type_info == ^^decltype(0.0f64)) {
						return "std::float64_t";
					}
#	endif
#	if XTE_HAS_FLOAT128
					if (type_info == ^^decltype(0.0f128)) {
						return "std::float128_t";
					}
#	endif
#	if XTE_HAS_BFLOAT16
					if (type_info == ^^decltype(0.0bf16)) {
						return "std::bfloat16_t";
					}
#	endif
					if (type_info == ^^decltype(nullptr)) {
						return "std::nullptr_t";
					}
					if (type_info == ^^decltype(^^::)) {
						return "std::meta::info";
					}
					if (std::meta::is_class_type(type_info) || std::meta::is_union_type(type_info)) {
						return name_of::scope_of(type_info) + (xte::meta::is_closure_type(type_info) ? xte::string("<lambda>") : "<unnamed>");
					}
					if (std::meta::is_unsigned_type(type_info)) {
						return "unsigned " + xte::string(std::meta::display_string_of(std::meta::make_signed(type_info)));
					}
					return xte::string(std::meta::display_string_of(type_info));
				})() + extent_name;
			}
			static consteval xte::string scope_of(std::meta::info info) noexcept {
				if (std::meta::has_parent(info)) {
					if (std::meta::info parent_info = std::meta::parent_of(info); parent_info != ^^::) {
						return (std::meta::is_function(parent_info) ? name_of::func(parent_info) : xte::string(xte::meta::name_of(parent_info))) + "::";
					}
				}
				return "";
			}
			static consteval xte::string value(std::meta::info value_info) noexcept {
				return std::meta::extract<xte::type<xte::string()>*>(std::meta::substitute(
					^^decltype([]<std::meta::info value_info> static -> xte::string {
						static constexpr std::meta::info type_info = std::meta::remove_cv(std::meta::type_of(value_info));
						if constexpr (type_info == ^^bool) {
							return [:value_info:] ? "true" : "false";
						} else if constexpr (xte::is_char<typename[:type_info:]>) {
							return xte::escape([:value_info:]);
						} else if constexpr (xte::is_arithmetic<typename[:type_info:]>) {
							return xte::stringify_number([:value_info:]);
						} else if constexpr (type_info == ^^decltype(nullptr)) {
							return "nullptr";
						} else if constexpr (std::meta::is_pointer_type(type_info)) {
							return name_of::address_of(value_info);
						} else if constexpr (std::meta::is_member_pointer_type(type_info)) {
							static constexpr std::meta::info class_info = xte::meta::class_type_of(type_info);
							template for (constexpr std::meta::info member_info : std::define_static_array(std::meta::members_of(class_info, std::meta::access_context::unchecked()))) {
								if constexpr (requires { &[:member_info:] == [:value_info:]; }) {
									if constexpr (&[:member_info:] == [:value_info:]) {
										return "&" + name_of::type(class_info) + "::" + std::meta::identifier_of(member_info);
									}
								}
							}
							return name_of::address_of(value_info);
						} else if constexpr (std::meta::is_reflection_type(type_info)) {
							xte::string info_name = xte::meta::name_of([:value_info:]);
							return "^^" + ((std::meta::is_value([:value_info:]) && std::meta::is_reflection_type(std::meta::type_of([:value_info:]))) ? ("(" + info_name + ")") : info_name);
						} else if constexpr (std::meta::is_enum_type(type_info)) {
							xte::string type_name = name_of::type(type_info);
							template for (constexpr std::meta::info member_info : std::define_static_array(std::meta::enumerators_of(type_info))) {
								if constexpr ([:value_info:] == [:member_info:]) {
									return type_name + "::" + std::meta::identifier_of(member_info);
								}
							}
							return type_name + "{" + xte::stringify_number(std::to_underlying([:value_info:])) + "}";
						} else if constexpr (std::meta::is_array_type(type_info)) {
							xte::string item_names;
							template for (constexpr auto&& item : [:value_info:]) {
								if (item_names.size()) {
									item_names += ", ";
								}
								if constexpr (std::meta::is_array_type(std::meta::remove_reference(^^decltype(item)))) {
									item_names += name_of::value(std::meta::reflect_constant_array(item));
								} else {
									item_names += name_of::value(std::meta::reflect_constant(item));
								}
							}
							return "{" + item_names + "}";
						} else if constexpr (std::meta::is_class_type(type_info) || std::meta::is_union_type(type_info)) {
							xte::string member_names;
							template for (constexpr std::meta::info member_info : std::define_static_array(xte::meta::nonstatic_data_members_of(type_info))) {
								if (member_names.size()) {
									member_names += ", ";
								}
								member_names += "." + xte::string(std::meta::identifier_of(member_info)) + "=";
								if constexpr (std::meta::is_array_type(std::meta::type_of(member_info))) {
									member_names += name_of::value(std::meta::reflect_constant_array([:value_info:].[:member_info:]));
								} else {
									member_names += name_of::value(std::meta::reflect_constant([:value_info:].[:member_info:]));
								}
							}
							return name_of::type(type_info) + "{" + member_names + "}";
						}
					})::operator(),
					{ std::meta::reflect_constant(value_info) }
				))();
			}
			static consteval xte::string address_of(std::meta::info pointer_info) noexcept {
				static constexpr auto addresses = xte::state<>.set<0uz>;
				static constexpr auto get = []<auto* pointer> static -> xte::string {
					if constexpr (pointer) {
						xte::string name = xte::stringify_number(addresses.set<(addresses.get<[]{}> + 1)>.template get<> - 1, 16);
						name.insert(0, xte::string(16 - name.size(), '0'));
						return "<0x" + name + ">";
					} else {
						return "nullptr";
					}
				};
				return std::meta::extract<xte::type<xte::string()>*>(std::meta::substitute(
					^^decltype([]<auto* pointer> static -> xte::string {
						if constexpr (std::meta::is_function_type(std::meta::remove_pointer(^^decltype(pointer)))) {
							return get.operator()<pointer>();
						} else {
							return get.operator()<static_cast<void*>(pointer)>();
						}
					})::operator(),
					{ pointer_info }
				))();
			}
			static consteval xte::string ns(std::meta::info ns_info) noexcept {
				if (ns_info == ^^::) {
					return "::";
				}
				return name_of::scope_of(ns_info) + (std::meta::has_identifier(ns_info) ? xte::string(std::meta::identifier_of(ns_info)) : "<anonymous>");
			}
			static consteval xte::string var(std::meta::info var_info) noexcept {
				xte::string var_name;
				if (std::meta::has_template_arguments(var_info)) {
					var_name = xte::string(std::meta::identifier_of(std::meta::template_of(var_info))) + name_of::targs_of(var_info);
				} else {
					var_name = std::meta::identifier_of(var_info);
				}
				return name_of::scope_of(var_info) + var_name;
			}
		};
		return xte::string_view(std::define_static_string(([&] -> xte::string {
			if (std::meta::is_value(info) || std::meta::is_object(info)) {
				return name_of::value(info);
			}
			if (std::meta::is_annotation(info)) {
				return "[[=" + name_of::value(std::meta::constant_of(info)) + "]]";
			}
			if (std::meta::is_function(info) || std::meta::is_function_template(info)) {
				xte::string func_name = name_of::func(info);
				if (!std::meta::is_function_template(info)
					&& !std::meta::is_constructor(info)
					&& !std::meta::is_destructor(info)
					&& !std::meta::is_conversion_function(info))
				{
					func_name.prepend(name_of::type(std::meta::return_type_of(info)) + " ");
				}
				if (std::meta::is_explicit(info)) {
					func_name.prepend("explicit ");
				}
				if (std::meta::is_noexcept(info)) {
					func_name += " noexcept";
				}
				return func_name;
			}
			if (std::meta::is_type(info)) {
				return name_of::type(info);
			}
			if (std::meta::is_namespace(info)) {
				return name_of::ns(info);
			}
			if (std::meta::is_variable(info) || std::meta::is_enumerator(info)) {
				return name_of::var(info);
			}
			if (std::meta::is_template(info)) {
				return name_of::scope_of(info) + std::meta::identifier_of(info) + "<...>";
			}
			throw std::meta::exception("reflection does not represent a nameable entity", info);
		})()));
	}
}

#endif
