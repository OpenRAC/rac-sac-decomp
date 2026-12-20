/* asinf -- 252 bytes. FE.REL 0x0CD230 (31 placements).
 *
 * Not a match. Profile sdk991111:-O2 -G0.
 * First difference: body byte 0x40; 5 of 63 words differ.
 * Same shape as the arc cosine sibling: retail calls the absolute-value
 * function for the range test, while the compiler expands it inline as one
 * abs instruction and reverses the comparison. The rest matches. The
 * mismatch class is builtin expansion.
 *
 * Single-precision arc sine wrapper in the libm style. It calls the core
 * routine, returns the result directly for the IEEE mode or NaN input, and
 * for arguments outside the valid range reports a domain error through the
 * matherr hook and errno.
 *
 * Reopen with fabsf declared so the compiler does not treat it as a builtin
 * (an old-style declaration or a differently typed prototype), applying
 * whatever works to the arc cosine sibling at the same time.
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
extern float __ieee754_asinf(float x);
extern char D_FE_0013E420[];

float asinf(float x) /* wrapper asinf */
{
    float z;
    struct exception exc;
    z = __ieee754_asinf(x);
    if (__fdlib_version == _IEEE_ || isnanf(x)) return z;
    if (fabsf(x) > (float)1.0) {
        /* asinf(|x|>1) */
        exc.type = DOMAIN;
        exc.name = D_FE_0013E420;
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
