/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/0012E548.c. */

typedef int s32;

/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_001259F0 (NTSC-U func_001259F0, commit 403f30a9) */
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern long func_0019BCA0(s32);
long func_0019BCE8(int id) {
    s32 s = func_0019A4F0();
    long r = func_0019BCA0(id);
    if (s) {
        func_0019A540();
    }
    return r;
}
