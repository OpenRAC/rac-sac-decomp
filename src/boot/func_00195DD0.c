/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/0012B300.c.
 * Preserve the upstream notices accompanying the C source. */

typedef int s32;

extern void func_001848AC(void *, s32, s32);
extern s32 D_001D01A4[];
extern s32 D_00292F68[];

// Clears a global flag and reinitializes a system with a fixed mode, then returns 0.
s32 func_00195DD0(void) {
    D_001D01A4[0] = 0;
    func_001848AC((void *)D_00292F68, 0, 4);
    return 0;
}
