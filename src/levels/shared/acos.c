/* acos -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Double-precision arc cosine: calls the core routine and reports an argument
 * outside -1..1 through matherr and errno.
 *
 * Follows newlib libm/math/w_acos.c.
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
#define _POSIX_ 2

#define DOMAIN 1
#define EDOM 33

extern const int __fdlib_version;

#define _LIB_VERSION __fdlib_version
#define errno (*__errno())

extern int *__errno(void);
extern int matherr(struct exception *e);
extern int isnan(double x);
extern double fabs(double x);
extern double __ieee754_acos(double x);

double acos(double x)           /* wrapper acos */
{
    double z;
    struct exception exc;
    z = __ieee754_acos(x);
    if (_LIB_VERSION == _IEEE_ || isnan(x)) return z;
    if (fabs(x) > 1.0) {
        /* acos(|x|>1) */
        exc.type = DOMAIN;
        exc.name = "acos";
        exc.err = 0;
        exc.arg1 = exc.arg2 = x;
        exc.retval = 0.0;
        if (_LIB_VERSION == _POSIX_)
            errno = EDOM;
        else if (!matherr(&exc)) {
            errno = EDOM;
        }
        if (exc.err != 0)
            errno = exc.err;
        return exc.retval;
    } else
        return z;
}
