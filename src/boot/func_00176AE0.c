/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/00139940.c.
 * Preserve the upstream notices accompanying the C source. */

typedef unsigned char u8;
typedef int s32;

/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012D4D8 (NTSC-U func_0012D4D8, commit 403f30a9) */
extern int *func_00176740(void);
extern void func_00191840(int n);
extern void func_00190A60(int n, int id);
extern s32 func_00190A40();
extern void func_001918A8();
s32 func_00176AE0(s32 a0) {
    u8 *p;
    s32 old;
    p = (u8 *)func_00176740();
    old = *(s32 *)(p + 8);
    if (a0 == 0) {
        func_00191840(2);
        func_00190A60(2, *(s32 *)(p + 0xC));
        *(s32 *)(p + 0xC) = 0;
        *(s32 *)(p + 8) = 0;
    } else {
        if (old != 0) {
            func_00191840(2);
            func_00190A60(2, *(s32 *)(p + 0xC));
        }
        *(s32 *)(p + 8) = a0;
        *(s32 *)(p + 0xC) = func_00190A40(2, a0, -1);
        func_001918A8(2);
    }
    return old;
}
