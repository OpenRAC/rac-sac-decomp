/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/boot/atan2f.c
 */

/* func_0017AE18 -- newlib libm/math/wf_atan2.c (public Newlib 1.9.0, adapted 2026-10-17).
 * Name string lives in the shared .rodata pool (sidecar .map). */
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
extern int *func_00184660(void);
#define errno (*func_00184660())
extern int func_0017FB68(struct exception *e);
extern int func_00180320(float x);
extern float __ieee754_atan2f(float y, float x);

float func_0017AE18(float y, float x) /* wrapper func_0017AE18 */
{
    float z;
    struct exception exc;
    z = __ieee754_atan2f(y, x);
    if (__fdlib_version == _IEEE_ || func_00180320(x) || func_00180320(y)) return z;
    if (x == (float)0.0 && y == (float)0.0) {
        /* func_0017AE18(+-0,+-0) */
        exc.arg1 = y;
        exc.arg2 = x;
        exc.err = 0;
        exc.type = DOMAIN;
        exc.name = "atan2f";
        exc.retval = 0.0;
        if (__fdlib_version == _POSIX_)
            errno = EDOM;
        else if (!func_0017FB68(&exc)) {
            errno = EDOM;
        }
        if (exc.err != 0) errno = exc.err;
        return (float)exc.retval;
    } else
        return z;
}

/* Public upstream: https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/wf_atan2.c
 * Retain the original SunPro permission notice below. */
/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 *
 */
