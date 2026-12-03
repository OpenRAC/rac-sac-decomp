/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/0012C648.c.
 * Preserve the upstream notices accompanying the C source. */

typedef unsigned char u8;
typedef int s32;

/* cflags: -G0 */
extern void func_001848AC(void *, s32, s32);
extern s32 D_001D01C0;
extern u8 D_00293428[];

s32 func_00199640(void) {
    D_001D01C0 = -1;
    func_001848AC(D_00293428, 0, 4);
    return 0;
}
