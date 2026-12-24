/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/001315F8.c.
 * Preserve the upstream notices accompanying the C source. */

typedef int s32;
typedef long s64;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s64 f10;
} Type1;

extern double func_00113F80(Type1 *arg0);

/* Packs four values into a request object and returns the double that
 * func_00113F80 makes from it. */
double func_00114BF0(s32 arg0, s32 arg1, s32 arg2, s64 arg3) {
    Type1 request;

    request.f0 = arg0;
    request.f4 = arg1;
    request.f8 = arg2;
    request.f10 = arg3;
    return func_00113F80(&request);
}
