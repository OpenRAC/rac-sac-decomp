/* func_0017B200 -- 1288 bytes.
 *
 * A function of the boot executable at 0x0017B200; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * The powf of newlib (libm/math/wf_pow.c): it calls the power function
 * itself and reports domain, overflow and underflow errors as the library
 * version asks for.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/powf.c.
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
#define OVERFLOW 3
#define UNDERFLOW 4
#define EDOM 33
#define ERANGE 34

#define HUGE ((float)3.40282346638528860e+38)
extern const union { double d; } D_00204358;
#define HUGE_VAL (D_00204358.d)

extern const int D_00204360;
extern int func_00184660(void);
#define errno (*(int *)func_00184660())
extern int func_0017FB68(void *x);
extern int func_00180320(float x);
extern int func_00180210(float x);
extern double func_0017FB90(double x);
extern float func_0017CDD8(float x, float y);

float func_0017B200(float x, float y) /* wrapper powf */
{
    float z;
    struct exception exc;
    z = func_0017CDD8(x, y);
    if (D_00204360 == _IEEE_ || func_00180320(y)) return z;
    if (func_00180320(x)) {
        if (y == (float)0.0) {
            /* powf(NaN,0.0) */
            /* error only if _LIB_VERSION == _SVID_ & _XOPEN_ */
            exc.type = DOMAIN;
            exc.name = "powf";
            exc.err = 0;
            exc.arg1 = (double)x;
            exc.arg2 = (double)y;
            exc.retval = x;
            if (D_00204360 == _IEEE_ ||
                D_00204360 == _POSIX_) exc.retval = 1.0;
            else if (!func_0017FB68(&exc)) {
                errno = EDOM;
            }
            if (exc.err != 0)
                errno = exc.err;
            return (float)exc.retval;
        } else
            return z;
    }
    if (x == (float)0.0) {
        if (y == (float)0.0) {
            /* powf(0.0,0.0) */
            /* error only if _LIB_VERSION == _SVID_ */
            exc.type = DOMAIN;
            exc.name = "powf";
            exc.err = 0;
            exc.arg1 = (double)x;
            exc.arg2 = (double)y;
            exc.retval = 0.0;
            if (D_00204360 != _SVID_) exc.retval = 1.0;
            else if (!func_0017FB68(&exc)) {
                errno = EDOM;
            }
            if (exc.err != 0)
                errno = exc.err;
            return (float)exc.retval;
        }
        if (func_00180210(y) && y < (float)0.0) {
            /* 0**neg */
            exc.type = DOMAIN;
            exc.name = "powf";
            exc.err = 0;
            exc.arg1 = (double)x;
            exc.arg2 = (double)y;
            if (D_00204360 == _SVID_)
                exc.retval = 0.0;
            else
                exc.retval = -HUGE_VAL;
            if (D_00204360 == _POSIX_)
                errno = EDOM;
            else if (!func_0017FB68(&exc)) {
                errno = EDOM;
            }
            if (exc.err != 0)
                errno = exc.err;
            return (float)exc.retval;
        }
        return z;
    }
    if (!func_00180210(z)) {
        if (func_00180210(x) && func_00180210(y)) {
            if (func_00180320(z)) {
                /* neg**non-integral */
                exc.type = DOMAIN;
                exc.name = "powf";
                exc.err = 0;
                exc.arg1 = (double)x;
                exc.arg2 = (double)y;
                if (D_00204360 == _SVID_)
                    exc.retval = 0.0;
                else
                    exc.retval = 0.0 / 0.0;	/* X/Open allow NaN */
                if (D_00204360 == _POSIX_)
                    errno = EDOM;
                else if (!func_0017FB68(&exc)) {
                    errno = EDOM;
                }
                if (exc.err != 0)
                    errno = exc.err;
                return (float)exc.retval;
            } else {
                /* powf(x,y) overflow */
                exc.type = OVERFLOW;
                exc.name = "powf";
                exc.err = 0;
                exc.arg1 = (double)x;
                exc.arg2 = (double)y;
                if (D_00204360 == _SVID_) {
                    exc.retval = HUGE;
                    y *= 0.5;
                    if (x < 0.0 && func_0017FB90(y) != y) exc.retval = -HUGE;
                } else {
                    exc.retval = HUGE_VAL;
                    y *= 0.5;
                    if (x < 0.0 && func_0017FB90(y) != y) exc.retval = -HUGE_VAL;
                }
                if (D_00204360 == _POSIX_)
                    errno = ERANGE;
                else if (!func_0017FB68(&exc)) {
                    errno = ERANGE;
                }
                if (exc.err != 0)
                    errno = exc.err;
                return (float)exc.retval;
            }
        }
    }
    if (z == (float)0.0 && func_00180210(x) && func_00180210(y)) {
        /* powf(x,y) underflow */
        exc.type = UNDERFLOW;
        exc.name = "powf";
        exc.err = 0;
        exc.arg1 = (double)x;
        exc.arg2 = (double)y;
        exc.retval = 0.0;
        if (D_00204360 == _POSIX_)
            errno = ERANGE;
        else if (!func_0017FB68(&exc)) {
            errno = ERANGE;
        }
        if (exc.err != 0)
            errno = exc.err;
        return (float)exc.retval;
    }
    return z;
}

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */
