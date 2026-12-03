/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/00127DA0.c.
 * Preserve the upstream notices accompanying the C source. */

typedef int s32;

/* cflags: -G0 */
extern s32 func_00191190(s32, void *);

s32 func_0019C990(s32 val) {
    s32 tmp = val;
    return func_00191190(0x10, &tmp);
}
