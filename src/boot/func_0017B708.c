/* func_0017B708 -- 276 bytes.
 *
 * A function of the boot executable at 0x0017B708; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Square root of a float (newlib wf_sqrt.c): calls the raw routine and reports
 * a negative argument through the math error handler and errno.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sqrtf.c.
 */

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

extern const int D_00204360;
extern const char D_00203970[]; /* "sqrtf" */
extern const double D_00203978; /* not a number */
extern int *func_00184660(void);
#define errno (*func_00184660())
extern int func_0017FB68(struct exception *e);
extern double func_00115818(float x); /* float to double */
extern float func_00114C20(double x); /* double to float */
extern int func_00180320(float x);
extern float func_0017DA48(float x);

float func_0017B708(float x)
{
    float z;
    struct exception exc;
    z = func_0017DA48(x);
    if (D_00204360 == _IEEE_ || func_00180320(x)) return z;
    if (x < (float)0.0) {
        /* negative argument */
        exc.type = DOMAIN;
        exc.name = (char *)D_00203970;
        exc.err = 0;
        exc.arg1 = exc.arg2 = func_00115818(x);
        if (D_00204360 == _SVID_)
            exc.retval = 0.0;
        else
            exc.retval = D_00203978;
        if (D_00204360 == _POSIX_)
            errno = EDOM;
        else if (!func_0017FB68(&exc)) {
            errno = EDOM;
        }
        if (exc.err != 0) errno = exc.err;
        return func_00114C20(exc.retval);
    } else
        return z;
}
