/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/0012DD90.c.
 * Preserve the upstream notices accompanying the C source. */

typedef unsigned int u32;
typedef int s32;

/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00125290 (NTSC-U func_00125290, commit 403f30a9) */
extern s32 func_0019A4F0(void);
extern s32 func_0019A540(void);
extern void func_0019ADE0(int);
extern s32 func_0019B658(void);
extern void func_0019B150(s32);

s32 func_0019B040(void) {
    s32 r = func_0019A4F0();
    u32 v = *(volatile u32 *)0x10001010;

    if (v & 0x80) {
        if (r != 0) {
            func_0019A540();
        }
        return 1;
    }
    func_0019ADE0((int)((v & 0xFFFFF3FF) | 0x80));
    func_0019B150(func_0019B658());
    if (r != 0) {
        func_0019A540();
    }
    return 0;
}
