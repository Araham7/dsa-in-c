/* DSA-in-C book: the standard headers that the in-browser C compiler knows.
   The functions are written in JavaScript in rt.js. MIT License. */
(function (G) {
'use strict';
const CC = G.CC = G.CC || {};
const SIZE = 'typedef unsigned long size_t;\n';
CC.PRELUDE = `int __builtin_popcount(unsigned int); int __builtin_popcountl(unsigned long); int __builtin_popcountll(unsigned long long);
int __builtin_ctz(unsigned int); int __builtin_ctzl(unsigned long); int __builtin_ctzll(unsigned long long);
int __builtin_clz(unsigned int); int __builtin_clzl(unsigned long); int __builtin_clzll(unsigned long long);
int __builtin_parity(unsigned int); int __builtin_parityll(unsigned long long); int __builtin_ffs(int); int __builtin_ffsll(long long);
long __builtin_expect(long, long); void __builtin_unreachable(void); void __builtin_trap(void);
int __builtin_abs(int); unsigned int __builtin_bswap32(unsigned int); unsigned long __builtin_bswap64(unsigned long);
`;
CC.HEADERS = {
'stdio.h': SIZE + `typedef struct __FILE FILE;
#define NULL ((void*)0)
#define EOF (-1)
#define stdin ((FILE*)1)
#define stdout ((FILE*)2)
#define stderr ((FILE*)3)
#define BUFSIZ 8192
#define _IOFBF 0
#define _IOLBF 1
#define _IONBF 2
int printf(const char *, ...); int fprintf(FILE *, const char *, ...); int sprintf(char *, const char *, ...); int snprintf(char *, size_t, const char *, ...);
int puts(const char *); int putchar(int); int fputs(const char *, FILE *); int fputc(int, FILE *); int putc(int, FILE *);
int getchar(void); int getc(FILE *); int fgetc(FILE *); int ungetc(int, FILE *); char *fgets(char *, int, FILE *);
int scanf(const char *, ...); int sscanf(const char *, const char *, ...); int fscanf(FILE *, const char *, ...);
int fflush(FILE *); int setvbuf(FILE *, char *, int, size_t); void setbuf(FILE *, char *); void perror(const char *);
size_t fwrite(const void *, size_t, size_t, FILE *);
`,
'stdlib.h': SIZE + `#define NULL ((void*)0)
#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1
#define RAND_MAX 2147483647
void *malloc(size_t); void *calloc(size_t, size_t); void *realloc(void *, size_t); void free(void *);
void exit(int); void abort(void); int atexit(void (*)(void));
int atoi(const char *); long atol(const char *); long long atoll(const char *); double atof(const char *);
long strtol(const char *, char **, int); long long strtoll(const char *, char **, int);
unsigned long strtoul(const char *, char **, int); unsigned long long strtoull(const char *, char **, int); double strtod(const char *, char **);
int abs(int); long labs(long); long long llabs(long long);
void qsort(void *, size_t, size_t, int (*)(const void *, const void *));
void *bsearch(const void *, const void *, size_t, size_t, int (*)(const void *, const void *));
int rand(void); void srand(unsigned int); char *getenv(const char *);
typedef struct { int quot; int rem; } div_t; div_t div(int, int);
`,
'string.h': SIZE + `#define NULL ((void*)0)
size_t strlen(const char *); char *strcpy(char *, const char *); char *strncpy(char *, const char *, size_t);
char *strcat(char *, const char *); char *strncat(char *, const char *, size_t);
int strcmp(const char *, const char *); int strncmp(const char *, const char *, size_t);
char *strchr(const char *, int); char *strrchr(const char *, int); char *strstr(const char *, const char *);
char *strdup(const char *); char *strndup(const char *, size_t); char *strtok(char *, const char *);
size_t strspn(const char *, const char *); size_t strcspn(const char *, const char *); char *strpbrk(const char *, const char *);
void *memset(void *, int, size_t); void *memcpy(void *, const void *, size_t); void *memmove(void *, const void *, size_t);
int memcmp(const void *, const void *, size_t); void *memchr(const void *, int, size_t); char *strerror(int);
`,
'math.h': `#define INFINITY (__builtin_inff())
#define NAN (__builtin_nanf())
#define HUGE_VAL (__builtin_inf())
#define isnan(x) __builtin_isnan(x)
#define isinf(x) __builtin_isinf(x)
#define isfinite(x) __builtin_isfinite(x)
#define signbit(x) __builtin_signbit(x)
float __builtin_inff(void); float __builtin_nanf(void); double __builtin_inf(void);
int __builtin_isnan(double); int __builtin_isinf(double); int __builtin_isfinite(double); int __builtin_signbit(double);
double sqrt(double); double cbrt(double); double pow(double, double); double fabs(double); double floor(double); double ceil(double);
double round(double); double trunc(double); double fmod(double, double); double exp(double); double exp2(double); double log(double); double log2(double); double log10(double); double log1p(double);
double sin(double); double cos(double); double tan(double); double asin(double); double acos(double); double atan(double); double atan2(double, double);
double sinh(double); double cosh(double); double tanh(double); double hypot(double, double); double fmin(double, double); double fmax(double, double);
double copysign(double, double); double nextafter(double, double); long lround(double); long long llround(double); double rint(double); long lrint(double); double ldexp(double, int); double frexp(double, int *);
double lgamma(double); double tgamma(double); double erf(double);
long double sqrtl(long double); long double fabsl(long double); long double powl(long double, long double); long double logl(long double); long double expl(long double); long double floorl(long double); long double ceill(long double); long double roundl(long double); long double log2l(long double); long double log10l(long double); long double fmodl(long double, long double);
float sqrtf(float); float fabsf(float); float floorf(float); float ceilf(float); float roundf(float); float powf(float, float); float fmodf(float, float); float sinf(float); float cosf(float); float expf(float); float logf(float);
`,
'limits.h': `#define CHAR_BIT 8
#define SCHAR_MIN (-128)
#define SCHAR_MAX 127
#define UCHAR_MAX 255
#define CHAR_MIN (-128)
#define CHAR_MAX 127
#define SHRT_MIN (-32768)
#define SHRT_MAX 32767
#define USHRT_MAX 65535
#define INT_MIN (-2147483647-1)
#define INT_MAX 2147483647
#define UINT_MAX 4294967295U
#define LONG_MIN (-9223372036854775807L-1L)
#define LONG_MAX 9223372036854775807L
#define ULONG_MAX 18446744073709551615UL
#define LLONG_MIN (-9223372036854775807LL-1LL)
#define LLONG_MAX 9223372036854775807LL
#define ULLONG_MAX 18446744073709551615ULL
`,
'stdint.h': SIZE + `typedef signed char int8_t; typedef unsigned char uint8_t; typedef short int16_t; typedef unsigned short uint16_t;
typedef int int32_t; typedef unsigned int uint32_t; typedef long int64_t; typedef unsigned long uint64_t;
typedef long intptr_t; typedef unsigned long uintptr_t; typedef long intmax_t; typedef unsigned long uintmax_t;
typedef signed char int_least8_t; typedef int int_fast32_t; typedef long int_fast64_t; typedef unsigned int uint_fast32_t; typedef unsigned long uint_fast64_t;
#define INT8_MIN (-128)
#define INT8_MAX 127
#define UINT8_MAX 255
#define INT16_MIN (-32768)
#define INT16_MAX 32767
#define UINT16_MAX 65535
#define INT32_MIN (-2147483647-1)
#define INT32_MAX 2147483647
#define UINT32_MAX 4294967295U
#define INT64_MIN (-9223372036854775807L-1)
#define INT64_MAX 9223372036854775807L
#define UINT64_MAX 18446744073709551615UL
#define SIZE_MAX 18446744073709551615UL
#define INTPTR_MAX 9223372036854775807L
#define INT64_C(x) x##L
#define UINT64_C(x) x##UL
#define INT32_C(x) x
#define UINT32_C(x) x##U
`,
'inttypes.h': `#include <stdint.h>
#define PRId64 "ld"
#define PRIu64 "lu"
#define PRIx64 "lx"
#define PRId32 "d"
#define PRIu32 "u"
#define PRIx32 "x"
`,
'stdbool.h': `#define bool _Bool
#define true 1
#define false 0
#define __bool_true_false_are_defined 1
`,
'stddef.h': SIZE + `typedef long ptrdiff_t;
typedef struct { long long __a; long double __b; } max_align_t;
#define NULL ((void*)0)
#define offsetof(t, m) __builtin_offsetof(t, m)
`,
'ctype.h': `int isalpha(int); int isdigit(int); int isalnum(int); int isspace(int); int isupper(int); int islower(int);
int ispunct(int); int isxdigit(int); int isprint(int); int iscntrl(int); int isgraph(int); int isblank(int); int toupper(int); int tolower(int);
`,
'time.h': SIZE + `typedef long time_t; typedef long clock_t;
#define CLOCKS_PER_SEC 1000000L
#define NULL ((void*)0)
time_t time(time_t *); clock_t clock(void); double difftime(time_t, time_t);
`,
'assert.h': `#undef assert
#ifdef NDEBUG
#define assert(e) ((void)0)
#else
#define assert(e) ((e) ? (void)0 : __assert_fail(#e, __FILE__, __LINE__, __func__))
#endif
void __assert_fail(const char *, const char *, unsigned int, const char *);
#define static_assert _Static_assert
`,
'float.h': `#define DBL_MAX 1.79769313486231570815e+308
#define DBL_MIN 2.22507385850720138309e-308
#define DBL_EPSILON 2.22044604925031308085e-16
#define DBL_DIG 15
#define FLT_MAX 3.40282346638528859812e+38F
#define FLT_MIN 1.17549435082228750797e-38F
#define FLT_EPSILON 1.19209289550781250000e-7F
#define FLT_DIG 6
`,
'stdarg.h': '',
'errno.h': 'int errno;\n#define ERANGE 34\n#define EDOM 33\n',
};
})(globalThis);
