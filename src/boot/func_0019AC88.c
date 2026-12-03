/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/0012DAB8.c.
 * Preserve the upstream notices accompanying the C source. */

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00124FB8 (NTSC-U func_00124FB8, commit 403f30a9) */
/* libkernl: patch IOP memory from the address/value table when the IOP is not yet up; 2.9-ee-991111 */
typedef struct { u32 a; u32 v; } Type1;

extern void func_0019AC20(u32, u32);
extern void func_0019AC30(u32, void *, s32);
extern u32 func_0019AC78(u32);
extern void func_00190FE0(s32);
extern Type1 D_001D1118[];
extern u8 D_001D09B0[];
extern u8 D_001D10F0[];

void func_0019AC88(void) {
    u32 i;

    if (*(volatile u32 *)0x10001810 & 0x100) {
        return;
    }
    func_0019AC20(D_001D1118[0].a, D_001D1118[0].v);
    func_0019AC30(0x80076000, D_001D09B0, 0x740);
    func_0019AC30(0x82000, D_001D10F0, 0x28);
    func_00190FE0(0);
    func_00190FE0(2);
    func_0019AC20(D_001D1118[1].a, D_001D1118[1].v);
    for (i = 2; i < 8; i++) {
        func_0019AC20(D_001D1118[i].a, func_0019AC78(D_001D1118[i].a));
    }
}
