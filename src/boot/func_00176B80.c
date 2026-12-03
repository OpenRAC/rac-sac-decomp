/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/001384F0.c.
 * Preserve the upstream notices accompanying the C source. */

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed char s8;
typedef int s32;

/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012C088 (NTSC-U func_0012C088, commit 403f30a9) */
extern s32 sceOpen(void *, s32);
extern s32 func_00196680(s32, void *, s32);
extern void func_001962C8(s32);
extern s32 atoi(void *);
extern u8 D_002037F0[];

s32 func_00176B80(void) {
    s8 buf[0x100];
    s8 *p;
    s32 fd;
    u32 i;
    s8 c;

    fd = sceOpen(D_002037F0, 1);
    if (fd < 0) {
        return -1;
    }
    i = 0;
    p = buf;
    while (i < 0x100) {
        func_00196680(fd, p, 1);
        c = *p;
        p++;
        if (c == 0) {
            break;
        }
        i++;
    }
    func_001962C8(fd);
    return 0x1315670 < atoi(buf + (i - 9));
}
