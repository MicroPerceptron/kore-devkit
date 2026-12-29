/* SPDX-License-Identifier: MPL-2.0 */
/* Generated from the libm bindings in kore-c. */
#ifndef KORE_MATH_H
#define KORE_MATH_H
#ifdef __cplusplus
extern "C" {
#endif // __cplusplus
double acos(double) __asm__("kore_math_acos");
float acosf(float) __asm__("kore_math_acosf");
double acosh(double) __asm__("kore_math_acosh");
float acoshf(float) __asm__("kore_math_acoshf");
double asin(double) __asm__("kore_math_asin");
float asinf(float) __asm__("kore_math_asinf");
double asinh(double) __asm__("kore_math_asinh");
float asinhf(float) __asm__("kore_math_asinhf");
double atan(double) __asm__("kore_math_atan");
float atanf(float) __asm__("kore_math_atanf");
double atan2(double, double) __asm__("kore_math_atan2");
float atan2f(float, float) __asm__("kore_math_atan2f");
double atanh(double) __asm__("kore_math_atanh");
float atanhf(float) __asm__("kore_math_atanhf");
double cbrt(double) __asm__("kore_math_cbrt");
float cbrtf(float) __asm__("kore_math_cbrtf");
double ceil(double) __asm__("kore_math_ceil");
float ceilf(float) __asm__("kore_math_ceilf");
double copysign(double, double) __asm__("kore_math_copysign");
float copysignf(float, float) __asm__("kore_math_copysignf");
double cos(double) __asm__("kore_math_cos");
float cosf(float) __asm__("kore_math_cosf");
double cosh(double) __asm__("kore_math_cosh");
float coshf(float) __asm__("kore_math_coshf");
double erf(double) __asm__("kore_math_erf");
float erff(float) __asm__("kore_math_erff");
double erfc(double) __asm__("kore_math_erfc");
float erfcf(float) __asm__("kore_math_erfcf");
double exp(double) __asm__("kore_math_exp");
float expf(float) __asm__("kore_math_expf");
double exp2(double) __asm__("kore_math_exp2");
float exp2f(float) __asm__("kore_math_exp2f");
double expm1(double) __asm__("kore_math_expm1");
float expm1f(float) __asm__("kore_math_expm1f");
double fabs(double) __asm__("kore_math_fabs");
float fabsf(float) __asm__("kore_math_fabsf");
double fdim(double, double) __asm__("kore_math_fdim");
float fdimf(float, float) __asm__("kore_math_fdimf");
double floor(double) __asm__("kore_math_floor");
float floorf(float) __asm__("kore_math_floorf");
double fma(double, double, double) __asm__("kore_math_fma");
float fmaf(float, float, float) __asm__("kore_math_fmaf");
double fmax(double, double) __asm__("kore_math_fmax");
float fmaxf(float, float) __asm__("kore_math_fmaxf");
double fmin(double, double) __asm__("kore_math_fmin");
float fminf(float, float) __asm__("kore_math_fminf");
double fmod(double, double) __asm__("kore_math_fmod");
float fmodf(float, float) __asm__("kore_math_fmodf");
double frexp(double, int *) __asm__("kore_math_frexp");
float frexpf(float, int *) __asm__("kore_math_frexpf");
double hypot(double, double) __asm__("kore_math_hypot");
float hypotf(float, float) __asm__("kore_math_hypotf");
int ilogb(double) __asm__("kore_math_ilogb");
int ilogbf(float) __asm__("kore_math_ilogbf");
double ldexp(double, int) __asm__("kore_math_ldexp");
float ldexpf(float, int) __asm__("kore_math_ldexpf");
double lgamma(double) __asm__("kore_math_lgamma");
float lgammaf(float) __asm__("kore_math_lgammaf");
double log(double) __asm__("kore_math_log");
float logf(float) __asm__("kore_math_logf");
double log10(double) __asm__("kore_math_log10");
float log10f(float) __asm__("kore_math_log10f");
double log1p(double) __asm__("kore_math_log1p");
float log1pf(float) __asm__("kore_math_log1pf");
double log2(double) __asm__("kore_math_log2");
float log2f(float) __asm__("kore_math_log2f");
double modf(double, double *) __asm__("kore_math_modf");
float modff(float, float *) __asm__("kore_math_modff");
double nextafter(double, double) __asm__("kore_math_nextafter");
float nextafterf(float, float) __asm__("kore_math_nextafterf");
double pow(double, double) __asm__("kore_math_pow");
float powf(float, float) __asm__("kore_math_powf");
double remainder(double, double) __asm__("kore_math_remainder");
float remainderf(float, float) __asm__("kore_math_remainderf");
double remquo(double, double, int *) __asm__("kore_math_remquo");
float remquof(float, float, int *) __asm__("kore_math_remquof");
double rint(double) __asm__("kore_math_rint");
float rintf(float) __asm__("kore_math_rintf");
double round(double) __asm__("kore_math_round");
float roundf(float) __asm__("kore_math_roundf");
double scalbn(double, int) __asm__("kore_math_scalbn");
float scalbnf(float, int) __asm__("kore_math_scalbnf");
double sin(double) __asm__("kore_math_sin");
float sinf(float) __asm__("kore_math_sinf");
double sinh(double) __asm__("kore_math_sinh");
float sinhf(float) __asm__("kore_math_sinhf");
double sqrt(double) __asm__("kore_math_sqrt");
float sqrtf(float) __asm__("kore_math_sqrtf");
double tan(double) __asm__("kore_math_tan");
float tanf(float) __asm__("kore_math_tanf");
double tanh(double) __asm__("kore_math_tanh");
float tanhf(float) __asm__("kore_math_tanhf");
double tgamma(double) __asm__("kore_math_tgamma");
float tgammaf(float) __asm__("kore_math_tgammaf");
double trunc(double) __asm__("kore_math_trunc");
float truncf(float) __asm__("kore_math_truncf");
/* IEEE binary32 and binary64. Each macro evaluates its argument once. */
#include <stdint.h>
#define INFINITY (1.0f / 0.0f)
#define NAN (0.0f / 0.0f)
#define HUGE_VALF INFINITY
#define HUGE_VAL ((double)INFINITY)
#define FP_NAN 0
#define FP_INFINITE 1
#define FP_ZERO 2
#define FP_SUBNORMAL 3
#define FP_NORMAL 4

static inline int __kore_fp_bits(double value, int single) {
#ifdef __cplusplus
    // Read the representation without accessing an inactive union member.
    uint64_t bits;
    __builtin_memcpy(&bits, &value, sizeof(bits));
#else
    union { double d; uint64_t u; } repr = { value };
    uint64_t bits = repr.u;
#endif
    uint64_t magnitude = bits & 0x7fffffffffffffffULL;
    uint64_t infinity = 0x7ff0000000000000ULL;
    uint64_t minimum = single ? 0x3810000000000000ULL : 0x0010000000000000ULL;
    int kind = magnitude > infinity ? FP_NAN :
               magnitude == infinity ? FP_INFINITE :
               magnitude == 0 ? FP_ZERO :
               magnitude < minimum ? FP_SUBNORMAL : FP_NORMAL;
    return kind | (int)(bits >> 63) * 8;
}
#define __KORE_FP(x) __kore_fp_bits((double)(x), sizeof(x) == sizeof(float))
#define fpclassify(x) (__KORE_FP(x) & 7)
#define signbit(x) ((__KORE_FP(x) & 8) != 0)
#define isnan(x) (fpclassify(x) == FP_NAN)
#define isinf(x) (fpclassify(x) == FP_INFINITE)
#define isfinite(x) (fpclassify(x) >= FP_ZERO)
#define isnormal(x) (fpclassify(x) == FP_NORMAL)
#ifdef __cplusplus
}  // extern "C"
#endif  // __cplusplus
#endif
