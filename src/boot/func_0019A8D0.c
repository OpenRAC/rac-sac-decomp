/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/0012D7B8.c.
 * Preserve the upstream notices accompanying the C source. */

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00124CB8 (NTSC-U func_00124CB8, commit 403f30a9) */
extern s32 func_0019A868();
typedef struct { u32 a; u32 b; } Type1;
extern Type1 D_001D0990[3];
extern u8 D_001D01E8[];
extern void func_0019A800(u32, u32);
extern void func_0019A810(u32, void *, s32);
extern u32 func_0019A858(u32);
extern void func_00190FE0(s32);
void func_0019A8D0(void) {
    u32 i;
    Type1 *p;
    if (func_0019A868() == 0) {
        return;
    }
    func_0019A800(D_001D0990[0].a, D_001D0990[0].b);
    func_0019A810(0x80074000, D_001D01E8, 0x7A8);
    func_00190FE0(0);
    func_00190FE0(2);
    func_0019A800(D_001D0990[1].a, D_001D0990[1].b);
    for (i = 2, p = &D_001D0990[2]; i < 3; i++, p++) {
        func_0019A800(p->a, func_0019A858(p->a));
    }
}
