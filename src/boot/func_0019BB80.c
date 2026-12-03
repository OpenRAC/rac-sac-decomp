/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/0012E548.c. */

typedef int s32;

/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_001259F0 (NTSC-U func_001259F0, commit 403f30a9) */
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern s32 func_0019BAA0(s32);
int func_0019BB80(int id) {
    s32 s = func_0019A4F0();
    s32 r = func_0019BAA0(id);
    if (s) {
        func_0019A540();
    }
    return r;
}
