/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/001299E0.c.
 * Preserve the upstream notices accompanying the C source. */

typedef unsigned int u32;
typedef int s32;

/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00121C38 (NTSC-U func_00121C38, commit 403f30a9) */
typedef struct {
    u32 f0 : 8;
    u32 f0_8 : 24;
    void *f4;
    s32 f8;
    u32 fC;
} Type1;

typedef struct {
    u32 f0;
    u32 f4;
    s32 f8;
    s32 fC;
} Type2;

extern void *D_0028FDA0;
extern void func_001941C0(void *, s32);
extern s32 func_00191130(Type2 *, s32);
extern s32 func_00191120(Type2 *, s32);

s32 func_00193EC0(s32 arg0, s32 arg1, Type1 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6)
{
    Type2 var1[2];
    s32 n;

    if ((u32)(arg3 - 16) > 0x60) {
        return 0;
    }
    n = 0;
    if (arg6 > 0) {
        n = 1;
        var1[0].f0 = (u32)arg4;
        var1[0].f4 = (u32)arg5;
        var1[0].f8 = arg6;
        var1[0].fC = 0;
        arg2->f4 = (void *)arg5;
        arg2->f0_8 = arg6;
        if (arg1 & 4) {
            func_001941C0((void *)arg4, arg6);
        }
    } else {
        arg2->f0_8 = 0;
        arg2->f4 = 0;
    }
    var1[n].f0 = (u32)arg2;
    var1[n].f4 = (u32)D_0028FDA0;
    var1[n].f8 = arg3;
    arg2->f8 = arg0;
    arg2->f0 = arg3;
    var1[n].fC = 0x44;
    n++;
    func_001941C0(arg2, arg3);
    if (arg1 & 1) {
        return func_00191130(var1, n);
    }
    return func_00191120(var1, n);
}
