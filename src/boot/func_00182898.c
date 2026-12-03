/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/00155760.c.
 * Preserve the upstream notices accompanying the C source. */

typedef unsigned char u8;
typedef unsigned int u32;

/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0013AA20 (NTSC-U func_0013AA20, commit 403f30a9) */
u8 func_00182898(u8 x) {
    u32 q = x >> 4;
    u8 r = (u8)(q * 6);
    return x - r;
}
