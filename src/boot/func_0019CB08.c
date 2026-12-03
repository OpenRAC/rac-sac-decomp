/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/0012CF80.c.
 * Preserve the upstream notices accompanying the C source. */

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00124488 (NTSC-U func_00124488, commit 403f30a9) */
typedef struct {
    s32 a;
    s32 b;
} Type1;

extern Type1 D_001D1508[8];
extern s32 D_001D1500;
extern u8 D_001D1188[];
extern s32 func_0019CAE8(s32);
extern void func_0019CAF8(s32, s32);
extern void func_0019CAA0(u32, void *, s32);
extern void func_00190FE0(s32);

void func_0019CB08(void) {
    u32 i;

    func_0019CAF8(D_001D1508[0].a, D_001D1508[0].b);
    func_0019CAA0(0x80075000, D_001D1188, 0x330);
    func_00190FE0(0);
    func_00190FE0(2);
    func_0019CAF8(D_001D1508[1].a, D_001D1508[1].b);
    func_0019CAF8(D_001D1508[2].a, D_001D1508[2].b);
    for (i = 3; i < 8; i++) {
        func_0019CAF8(D_001D1508[i].a, func_0019CAE8(D_001D1508[i].a));
    }
    D_001D1500 = func_0019CAE8(3);
}
