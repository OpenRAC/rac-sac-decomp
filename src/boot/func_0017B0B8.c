/* func_0017B0B8 -- 328 bytes.
 *
 * A function of the boot executable at 0x0017B0B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Natural logarithm of a float (newlib wf_log.c): calls the raw routine and
 * reports a zero or negative argument through the math error handler and errno.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/logf.c.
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
#define EDOM 33
#define ERANGE 34

#define HUGE ((double)3.40282347e+38F) /* FLT_MAX */

extern const int D_00204360;
extern union { unsigned int i[2]; double d; } D_00204358;
#define HUGE_VAL (D_00204358.d)
extern int *func_00184660(void);
#define errno (*func_00184660())
extern int func_0017FB68(struct exception *e);
extern int func_00180320(float x);
extern float func_0017CAB0(float x);

float func_0017B0B8(float x)
{
    float z;
    struct exception exc;
    z = func_0017CAB0(x);
    if (D_00204360 == _IEEE_ || func_00180320(x) || x > (float)0.0) return z;
    exc.name = "logf";
    exc.err = 0;
    exc.arg1 = exc.arg2 = (double)x;
    if (D_00204360 == _SVID_)
        exc.retval = -HUGE;
    else
        exc.retval = -HUGE_VAL;
    if (x == (float)0.0) {
        /* logf(0) */
        exc.type = SING;
        if (D_00204360 == _POSIX_)
            errno = ERANGE;
        else if (!func_0017FB68(&exc)) {
            errno = EDOM;
        }
    } else {
        /* logf(x<0) */
        exc.type = DOMAIN;
        if (D_00204360 == _POSIX_)
            errno = EDOM;
        else if (!func_0017FB68(&exc)) {
            errno = EDOM;
        }
    }
    if (exc.err != 0) errno = exc.err;
    return (float)exc.retval;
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
