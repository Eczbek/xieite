#define XTE_LANG(NAME, OP, MAJOR, ...) DETAIL_XTE_LANG(OP, XTE_LANG_##NAME##_MAJOR, XTE_LANG_##NAME##_MINOR, XTE_LANG_##NAME##_PATCH, MAJOR, __VA_ARGS__ __VA_OPT__(,) 0, 0)
#
#if defined(__STDC__) || defined(__STDC_VERSION__)
#	define XTE_LANG_C 1
#	if (__STDC_VERSION__) > 202311
#		define XTE_LANG_C_MAJOR 2026
#	elif (__STDC_VERSION__) > 201710
#		define XTE_LANG_C_MAJOR 2023
#	elif (__STDC_VERSION__) > 201112
#		define XTE_LANG_C_MAJOR 2017
#	elif (__STDC_VERSION__) > 199901
#		define XTE_LANG_C_MAJOR 2011
#	elif (__STDC_VERSION__) > 199409
#		define XTE_LANG_C_MAJOR 1999
#	elif defined(__STDC_VERSION__)
#		define XTE_LANG_C_MAJOR 1995
#	elif !defined(__CLASSIC_C__)
#		define XTE_LANG_C_MAJOR 1990
#	else
#		define XTE_LANG_C_MAJOR 1978
#	endif
#else
#	define XTE_LANG_C 0
#	define XTE_LANG_C_MAJOR 0
#endif
#define XTE_LANG_C_MINOR 0
#define XTE_LANG_C_PATCH 0
#
#ifdef __cplusplus
#	define XTE_LANG_CPP 1
#	if (defined(_MSVC_LANG) ? (_MSVC_LANG) : (__cplusplus)) > 202302
#		define XTE_LANG_CPP_MAJOR 2026
#	elif (defined(_MSVC_LANG) ? (_MSVC_LANG) : (__cplusplus)) > 202002
#		define XTE_LANG_CPP_MAJOR 2023
#	elif (defined(_MSVC_LANG) ? (_MSVC_LANG) : (__cplusplus)) > 201703
#		define XTE_LANG_CPP_MAJOR 2020
#	elif (defined(_MSVC_LANG) ? (_MSVC_LANG) : (__cplusplus)) > 201402
#		define XTE_LANG_CPP_MAJOR 2017
#	elif (defined(_MSVC_LANG) ? (_MSVC_LANG) : (__cplusplus)) > 201103
#		define XTE_LANG_CPP_MAJOR 2014
#	elif (defined(_MSVC_LANG) ? (_MSVC_LANG) : (__cplusplus)) > 199711
#		define XTE_LANG_CPP_MAJOR 2011
#	else
#		define XTE_LANG_CPP_MAJOR 1998
#	endif
#else
#	define XTE_LANG_CPP 0
#	define XTE_LANG_CPP_MAJOR 0
#endif
#define XTE_LANG_CPP_MINOR 0
#define XTE_LANG_CPP_PATCH 0
#
#ifdef __cplusplus_cli
#	define XTE_LANG_CPP_CLI 1
#else
#	define XTE_LANG_CPP_CLI 0
#endif
#define XTE_LANG_CPP_CLI_MAJOR 0
#define XTE_LANG_CPP_CLI_MINOR 0
#define XTE_LANG_CPP_CLI_PATCH 0
#
#ifdef __cplusplus_winrt
#	define XTE_LANG_CPP_CX 1
#else
#	define XTE_LANG_CPP_CX 0
#endif
#define XTE_LANG_CPP_CX_MAJOR 0
#define XTE_LANG_CPP_CX_MINOR 0
#define XTE_LANG_CPP_CX_PATCH 0
#
#ifdef __embedded_cplusplus
#	define XTE_LANG_CPP_EMBEDDED 1
#else
#	define XTE_LANG_CPP_EMBEDDED 0
#endif
#define XTE_LANG_CPP_EMBEDDED_MAJOR 0
#define XTE_LANG_CPP_EMBEDDED_MINOR 0
#define XTE_LANG_CPP_EMBEDDED_PATCH 0
#
#ifdef CPPWINRT_VERSION
#	define XTE_LANG_CPP_WINRT 1
#else
#	define XTE_LANG_CPP_WINRT 0
#endif
#define XTE_LANG_CPP_WINRT_MAJOR 0
#define XTE_LANG_CPP_WINRT_MINOR 0
#define XTE_LANG_CPP_WINRT_PATCH 0
#
#if defined(__CUDA__) || defined(__CUDACC__)
#	define XTE_LANG_CUDA 1
#else
#	define XTE_LANG_CUDA 0
#endif
#if XTE_LANG_CUDA && defined(CUDA_VERSION)
#	include <cuda.h>
#	define XTE_LANG_CUDA_MAJOR ((CUDA_VERSION) / 1000)
#	define XTE_LANG_CUDA_MINOR ((CUDA_VERSION) / 10 % 100)
#	define XTE_LANG_CUDA_PATCH ((CUDA_VERSION) % 10)
#else
#	define XTE_LANG_CUDA_MAJOR 0
#	define XTE_LANG_CUDA_MINOR 0
#	define XTE_LANG_CUDA_PATCH 0
#endif
#
#ifdef __GLSL__
#	define XTE_LANG_GLSL 1
#else
#	define XTE_LANG_GLSL 0
#endif
#if XTE_LANG_GLSL && defined(GLSL_VERSION)
#	define XTE_LANG_GLSL_MAJOR ((GLSL_VERSION) / 100)
#	define XTE_LANG_GLSL_MINOR ((GLSL_VERSION) % 100)
#else
#	define XTE_LANG_GLSL_MAJOR 0
#	define XTE_LANG_GLSL_MINOR 0
#endif
#define XTE_LANG_GLSL_PATCH 0
#
#ifdef __HLSL__
#	define XTE_LANG_HLSL 1
#	define XTE_LANG_HLSL_MAJOR (__SHADER_TARGET_MAJOR)
#	define XTE_LANG_HLSL_MINOR (__SHADER_TARGET_MINOR)
#else
#	define XTE_LANG_HLSL 0
#	define XTE_LANG_HLSL_MAJOR 0
#	define XTE_LANG_HLSL_MINOR 0
#endif
#define XTE_LANG_HLSL_PATCH 0
#
#ifdef __METAL__
#	define XTE_LANG_METAL 1
#	define XTE_LANG_METAL_MAJOR ((__METAL_VERSION__) / 100)
#	define XTE_LANG_METAL_MINOR ((__METAL_VERSION__) / 10 % 10)
#	define XTE_LANG_METAL_PATCH ((__METAL_VERSION__) % 10)
#else
#	define XTE_LANG_METAL 0
#	define XTE_LANG_METAL_MAJOR 0
#	define XTE_LANG_METAL_MINOR 0
#	define XTE_LANG_METAL_PATCH 0
#endif
#
#if defined(__OBJC__) || defined(__OBJC2__)
#	define XTE_LANG_OBJECTIVE_C 1
#	ifdef __OBJC2__
#		define XTE_LANG_OBJECTIVE_C_MAJOR 2
#	else
#		define XTE_LANG_OBJECTIVE_C_MAJOR 1
#	endif
#else
#	define XTE_LANG_OBJECTIVE_C 0
#	define XTE_LANG_OBJECTIVE_C_MAJOR 0
#endif
#define XTE_LANG_OBJECTIVE_C_MINOR 0
#define XTE_LANG_OBJECTIVE_C_PATCH 0
#
#if ((defined(__OBJC__) || defined(__OBJC2__)) && defined(__cplusplus)) || defined(__OBJCPP__)
#	define XTE_LANG_OBJECTIVE_CPP 1
#	ifdef __OBJC2__
#		define XTE_LANG_OBJECTIVE_CPP_MAJOR 2
#	else
#		define XTE_LANG_OBJECTIVE_CPP_MAJOR 1
#	endif
#else
#	define XTE_LANG_OBJECTIVE_CPP 0
#	define XTE_LANG_OBJECTIVE_CPP_MAJOR 0
#endif
#define XTE_LANG_OBJECTIVE_CPP_MINOR 0
#define XTE_LANG_OBJECTIVE_CPP_PATCH 0
#
#ifdef __PSSL__
#	define XTE_LANG_PSSL 1
#else
#	define XTE_LANG_PSSL 0
#endif
#define XTE_LANG_PSSL_MAJOR 0
#define XTE_LANG_PSSL_MINOR 0
#define XTE_LANG_PSSL_PATCH 0
#
#ifdef __SLANG__
#	define XTE_LANG_SLANG 1
#else
#	define XTE_LANG_SLANG 0
#endif
#define XTE_LANG_SLANG_MAJOR 0
#define XTE_LANG_SLANG_MINOR 0
#define XTE_LANG_SLANG_PATCH 0
#
#define DETAIL_XTE_LANG(OP, LHS_MAJOR, LHS_MINOR, LHS_PATCH, RHS_MAJOR, RHS_MINOR, RHS_PATCH, ...) \
	(((0 OP 1) == (1 OP 0)) \
		? (LHS_MAJOR OP (RHS_MAJOR)) \
			&& (LHS_MINOR OP (RHS_MINOR)) \
			&& (LHS_PATCH OP (RHS_PATCH)) \
		: (LHS_MAJOR OP (RHS_MAJOR)) \
			|| ((LHS_MAJOR == (RHS_MAJOR)) && (LHS_MINOR OP (RHS_MINOR))) \
			|| ((LHS_MINOR == (RHS_MINOR)) && (LHS_PATCH OP (RHS_PATCH))))

// https://github.com/cpredef/predef/blob/master/Standards.md#language-standards
// https://github.com/Microsoft/cppwinrt/issues/338
// https://github.com/Pikachuxxxx/Razix/blob/dd04eebd52c5989835d233bc59d0e2f18ecd3bb2/Engine/content/Shaders/ShaderCommon/ShaderInclude.Builtin.ShaderLangCommon.h
