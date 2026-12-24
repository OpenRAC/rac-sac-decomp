/* acosf -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Single-precision arc cosine: calls the core routine and reports an argument
 * outside -1..1 through matherr and errno.
 *
 * Follows newlib libm/math/wf_acos.c.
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

float acosf(float x) /* wrapper acosf */
{
    float z;
    struct exception exc;
    z = __ieee754_acosf(x);
    if (__fdlib_version == _IEEE_ || isnanf(x)) return z;
    if (fabsf(x) > (float)1.0) {
        /* acosf(|x|>1) */
        exc.type = DOMAIN;
        exc.name = "acosf";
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
