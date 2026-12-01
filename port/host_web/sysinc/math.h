#ifndef PSZ_WEB_MATH_H
#define PSZ_WEB_MATH_H
#define INFINITY (__builtin_inff())
#define NAN      (__builtin_nanf(""))
#define isnan(x) __builtin_isnan(x)
#define isinf(x) __builtin_isinf(x)
#define signbit(x) __builtin_signbit(x)
static inline float  sqrtf(float x)   { return __builtin_sqrtf(x); }
static inline double sqrt(double x)   { return __builtin_sqrt(x); }
static inline float  fabsf(float x)   { return __builtin_fabsf(x); }
static inline double fabs(double x)   { return __builtin_fabs(x); }
static inline float  ceilf(float x)   { return __builtin_ceilf(x); }
static inline double ceil(double x)   { return __builtin_ceil(x); }
static inline float  floorf(float x)  { return __builtin_floorf(x); }
static inline double floor(double x)  { return __builtin_floor(x); }
static inline float  truncf(float x)  { return __builtin_truncf(x); }
static inline double trunc(double x)  { return __builtin_trunc(x); }
static inline float  nearbyintf(float x)  { return __builtin_nearbyintf(x); }
static inline double nearbyint(double x)  { return __builtin_nearbyint(x); }
static inline float  rintf(float x)   { return __builtin_rintf(x); }
static inline double rint(double x)   { return __builtin_rint(x); }
static inline long   lrintf(float x)  { return (long)__builtin_rintf(x); }
static inline long   lrint(double x)  { return (long)__builtin_rint(x); }
static inline float  roundf(float x)  { return __builtin_roundf(x); }
static inline double round(double x)  { return __builtin_round(x); }
static inline float  copysignf(float x, float y)   { return __builtin_copysignf(x, y); }
static inline double copysign(double x, double y)  { return __builtin_copysign(x, y); }
static inline float  fminf(float x, float y)   { return isnan(x) ? y : (isnan(y) ? x : (x < y ? x : y)); }
static inline double fmin(double x, double y)  { return isnan(x) ? y : (isnan(y) ? x : (x < y ? x : y)); }
static inline float  fmaxf(float x, float y)   { return isnan(x) ? y : (isnan(y) ? x : (x > y ? x : y)); }
static inline double fmax(double x, double y)  { return isnan(x) ? y : (isnan(y) ? x : (x > y ? x : y)); }
#endif
