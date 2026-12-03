/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/00155580.c.
 * Preserve the upstream notices accompanying the C source. */

typedef unsigned char u8;
typedef signed char s8;
typedef int s32;

/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0013A840 (NTSC-U func_0013A840, commit 403f30a9) */
extern u8 D_001CDA08[];
extern void func_00182530(void);
s32 func_001825A0(void) {
    s8 *p = (s8 *)D_001CDA08;
    if (*p == 0) {
        func_00182530();
    }
    return *(s8 *)(p + 4) == 0x54;
}
