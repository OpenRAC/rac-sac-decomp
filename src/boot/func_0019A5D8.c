/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/0012CF28.c. */

typedef unsigned int u32;

typedef int s32;

/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00124430 (NTSC-U func_00124430, commit 403f30a9) */
s32 func_0019A5D8(s32 *dst, s32 *src, u32 n) {
    u32 i = 0;
    n >>= 2;
    if (n != 0) {
        do {
            s32 v = src[0];
            i++;
            src++;
            dst[0] = v;
            dst++;
        } while (i < n);
    }
    return 0;
}
