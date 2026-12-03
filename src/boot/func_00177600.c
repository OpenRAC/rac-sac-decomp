/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/00139A58.c.
 * Preserve the upstream notices accompanying the C source. */

typedef unsigned int u32;

u32 func_00177600(u32 a) {
    if (a >> 28 == 7) {
        a = a & 0xFFFFFFF;
        a = a | 0x80000000;
    }
    return a;
}
