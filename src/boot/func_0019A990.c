/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/0012D878.c.
 * Preserve the upstream notices accompanying the C source. */

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00124D78 (NTSC-U func_00124D78, commit 403f30a9) */
s32 func_0019A990(u8 *dst, u8 *src, u32 n) {
    u32 i = 0;
    u32 var1;
    if (n != 0) {
        do {
            u8 c = *src;
            i++;
            src++;
            var1 = i < n;
            *dst = c;
            dst++;
        } while (var1);
    }
    return 0;
}
