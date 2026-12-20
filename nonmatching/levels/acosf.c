/* acosf -- 252 bytes. FE.REL 0x0CD130 (31 placements).
 *
 * Not a match. Profile sdk991111:-O2 -G0.
 * First difference: body byte 0x40; 5 of 63 words differ.
 * Retail calls the absolute-value function for the range test, while the
 * compiler expands it inline as a single abs instruction and turns the
 * comparison around. The rest, including the error path and the name string
 * reference, matches. The mismatch class is builtin expansion.
 *
 * Single-precision arc cosine wrapper in the libm style. It calls the core
 * routine, returns the result directly for the IEEE mode or NaN input, and
 * for arguments outside the valid range reports a domain error through the
 * matherr hook and errno.
 *
 * Reopen with fabsf declared so the compiler does not recognise it as a
 * builtin (for example an old-style declaration without a prototype, or a
 * prototype that differs in type from the builtin), or when the original
 * header's declaration of fabsf is known.
 */
struct exception {
    int type;
    char *name;
    double arg1;
    double arg2;
    double retval;
    int err;
};

#define _IEEE_ (-1)
#define _SVID_ 0
#define _XOPEN_ 1
#define _POSIX_ 2
#define DOMAIN 1
#define EDOM 33

extern const int __fdlib_version;
extern int *__errno(void);
#define errno (*__errno())
extern int matherr(struct exception *e);
extern int isnanf(float x);
extern float fabsf(float x);
extern float __ieee754_acosf(float x);
extern char D_FE_0013E418[];

float acosf(float x) /* wrapper acosf */
{
    float z;
    struct exception exc;
    z = __ieee754_acosf(x);
    if (__fdlib_version == _IEEE_ || isnanf(x)) return z;
    if (fabsf(x) > (float)1.0) {
        /* acosf(|x|>1) */
        exc.type = DOMAIN;
        exc.name = D_FE_0013E418;
        exc.err = 0;
        exc.arg1 = exc.arg2 = (double)x;
        exc.retval = 0.0;
        if (__fdlib_version == _POSIX_)
            errno = EDOM;
        else if (!matherr(&exc)) {
            errno = EDOM;
        }
        if (exc.err != 0) errno = exc.err;
        return (float)exc.retval;
    } else
        return z;
}
