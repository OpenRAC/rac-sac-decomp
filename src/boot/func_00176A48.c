/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/00138D70.c.
 * Preserve the upstream notices accompanying the C source. */

typedef unsigned char u8;
typedef short s16;
typedef int s32;

/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012C908 (NTSC-U func_0012C908, commit 403f30a9) */
extern int *func_00176740(void);
/* libgraph: 2.9-ee-991111, @ee29 -O2 -G0 */
extern long long func_00191280(void);
extern void func_001911F0();

/* The callers pass 0. The parameter is unused here. */
s32 func_00176A48(int mode)
{
    u8 *p;
    p = (u8 *)func_00176740();
    if (*(s32 *)(p + 8) == 0)
    {
        func_001911F0();
        if (*(s16 *)p != 1)
        {
            return 1;
        }
        return (s32)((*(volatile unsigned long *)0x12001000 >> 13) & 1);
    }
    else
    {
        long v = func_00191280();
        long b = (v >> 13) & 1;
        if (*(s16 *)p != 1)
        {
            return 1;
        }
        return (s32)b;
    }
}
