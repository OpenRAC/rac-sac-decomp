/* func_0017AF40 -- 372 bytes.
 *
 * A function of the boot executable at 0x0017AF40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Exponential of a float (newlib wf_exp.c): calls the raw routine and reports
 * overflow and underflow through the math error handler and errno.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/expf.c.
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
#define SING 2
#define OVERFLOW 3
#define UNDERFLOW 4
#define EDOM 33
#define ERANGE 34

#define HUGE ((double)3.40282347e+38F) /* FLT_MAX */

extern const int D_00204360;
extern union { unsigned int i[2]; double d; } D_00204358;
#define HUGE_VAL (D_00204358.d)
extern int *func_00184660(void);
#define errno (*func_00184660())
extern int func_0017FB68(struct exception *e);
extern int func_00180210(float x);
extern float func_0017C7F8(float x);

static const float o_threshold = 8.8721679688e+01, /* 0x42b17180 */
    u_threshold = -1.0397208405e+02;                /* 0xc2cff1b5 */

float func_0017AF40(float x)
{
    float z;
    struct exception exc;
    z = func_0017C7F8(x);
    if (D_00204360 == _IEEE_) return z;
    if (func_00180210(x)) {
        if (x > o_threshold) {
            /* expf(finite) overflow */
            exc.type = OVERFLOW;
            exc.name = "expf";
            exc.err = 0;
            exc.arg1 = exc.arg2 = (double)x;
            if (D_00204360 == _SVID_)
                exc.retval = HUGE;
            else
                exc.retval = HUGE_VAL;
            if (D_00204360 == _POSIX_)
                errno = ERANGE;
            else if (!func_0017FB68(&exc)) {
                errno = ERANGE;
            }
            if (exc.err != 0) errno = exc.err;
            return exc.retval;
        } else if (x < u_threshold) {
            /* expf(finite) underflow */
            exc.type = UNDERFLOW;
            exc.name = "expf";
            exc.err = 0;
            exc.arg1 = exc.arg2 = (double)x;
            exc.retval = 0.0;
            if (D_00204360 == _POSIX_)
                errno = ERANGE;
            else if (!func_0017FB68(&exc)) {
                errno = ERANGE;
            }
            if (exc.err != 0) errno = exc.err;
            return exc.retval;
        }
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
