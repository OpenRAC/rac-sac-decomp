/* expf -- 372 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Wrapper of the single precision exponential: reports overflow and underflow
 * through matherr and errno.
 *
 * Follows newlib 1.9.0 libm/math/wf_exp.c:
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 * Developed at SunPro, a Sun Microsystems, Inc. business. Permission to use,
 * copy, modify, and distribute this software is freely granted, provided that
 * this notice is preserved.
 */

struct exception {
    int type;                               /* 0x00 */
    char *name;                             /* 0x04 */
    double arg1;                            /* 0x08 */
    double arg2;                            /* 0x10 */
    double retval;                          /* 0x18 */
    int err;                                /* 0x20 */
};

enum __fdlibm_version {
    __fdlibm_ieee = -1,
    __fdlibm_svid,
    __fdlibm_xopen,
    __fdlibm_posix
};

union __dmath {
    unsigned int i[2];
    double d;
};

#define _LIB_VERSION __fdlib_version
#define _IEEE_ __fdlibm_ieee
#define _SVID_ __fdlibm_svid
#define _POSIX_ __fdlibm_posix
#define OVERFLOW 3
#define UNDERFLOW 4
#define ERANGE 34
#define HUGE ((float)3.40282346638528860e+38)
#define HUGE_VAL (__infinity.d)
#define errno (*__errno())

extern const enum __fdlibm_version __fdlib_version;
extern const union __dmath __infinity;
extern int matherr(struct exception *);
extern int *__errno(void);
extern float __ieee754_expf(float);
extern int finitef(float);

float expf(float x)
{
    const float o_threshold = 8.8721679688e+01, u_threshold = -1.0397208405e+02;
    float z;
    struct exception exc;

    z = __ieee754_expf(x);
    if (_LIB_VERSION == _IEEE_) return z;
    if (finitef(x)) {
        if (x > o_threshold) {
            /* finite argument, overflow */
            exc.type = OVERFLOW;
            exc.name = "expf";
            exc.err = 0;
            exc.arg1 = exc.arg2 = (double)x;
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
            return (float)exc.retval;
        } else if (x < u_threshold) {
            /* finite argument, underflow */
            exc.type = UNDERFLOW;
            exc.name = "expf";
            exc.err = 0;
            exc.arg1 = exc.arg2 = (double)x;
            exc.retval = 0.0;
            if (_LIB_VERSION == _POSIX_)
                errno = ERANGE;
            else if (!matherr(&exc)) {
                errno = ERANGE;
            }
            if (exc.err != 0)
                errno = exc.err;
            return (float)exc.retval;
        }
    }
    return z;
}
