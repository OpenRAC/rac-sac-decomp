/* exp -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Double-precision exponential: calls the core routine and reports overflow and
 * underflow through matherr and errno.
 *
 * Follows newlib libm/math/w_exp.c.
 *
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 * Developed at SunPro, a Sun Microsystems, Inc. business. Permission to use, copy,
 * modify, and distribute this software is freely granted, provided that this
 * notice is preserved.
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
#define _POSIX_ 2

#define OVERFLOW 3
#define UNDERFLOW 4
#define ERANGE 34

#define HUGE 3.40282346638528860e+38

extern const int __fdlib_version;
extern const union { unsigned int i[2]; double d; } __infinity;

#define _LIB_VERSION __fdlib_version
#define HUGE_VAL (__infinity.d)
#define errno (*__errno())

extern int *__errno(void);
extern int matherr(struct exception *e);
extern int finite(double x);
extern double __ieee754_exp(double x);

#define o_threshold 7.09782712893383973096e+02   /* 0x40862E42, 0xFEFA39EF */
#define u_threshold (-7.45133219101941108420e+02)   /* 0xc0874910, 0xD52D3051 */

double exp(double x)            /* wrapper exp */
{
    double z;
    struct exception exc;
    z = __ieee754_exp(x);
    if (_LIB_VERSION == _IEEE_) return z;
    if (finite(x)) {
        if (x > o_threshold) {
            /* exp(finite) overflow */
            exc.type = OVERFLOW;
            exc.name = "exp";
            exc.err = 0;
            exc.arg1 = exc.arg2 = x;
            if (_LIB_VERSION == _SVID_)
                exc.retval = HUGE;
            else
                exc.retval = HUGE_VAL;
            if (_LIB_VERSION == _POSIX_)
                errno = ERANGE;
            else if (!matherr(&exc)) {
                errno = ERANGE;
            }
            if (exc.err != 0)
                errno = exc.err;
            return exc.retval;
        } else if (x < u_threshold) {
            /* exp(finite) underflow */
            exc.type = UNDERFLOW;
            exc.name = "exp";
            exc.err = 0;
            exc.arg1 = exc.arg2 = x;
            exc.retval = 0.0;
            if (_LIB_VERSION == _POSIX_)
                errno = ERANGE;
            else if (!matherr(&exc)) {
                errno = ERANGE;
            }
            if (exc.err != 0)
                errno = exc.err;
            return exc.retval;
        }
    }
    return z;
}
