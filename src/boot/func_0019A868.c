/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/0012D750.c.
 * Preserve the upstream notices accompanying the C source. */

typedef unsigned int u32;
typedef int s32;

/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00124C50 (NTSC-U func_00124C50, commit 403f30a9) */
extern void func_00190E10(s32 *);
extern void func_00190E00(s32 *);
s32 func_0019A868(void) {
    s32 a;
    u32 b;
    func_00190E10(&a);
    b = (a & 0xFFFF1FFF) | 0x2000;
    func_00190E00(&b);
    func_00190E10(&b);
    func_00190E00(&a);
    return ((b >> 13) & 7) == 0;
}
