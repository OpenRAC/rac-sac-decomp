/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/00127C70.c.
 * Preserve the upstream notices accompanying the C source. */

typedef int s32;

extern char D_00295AC8[];
extern s32 func_00191190(s32, void *);

/* Builds a four word debug record (16 bit id plus three parameters) and hands it to the core logger. */
s32 func_0019C780(s32 a0, s32 a1, s32 a2) {
    struct {
        s32 a;
        s32 b;
        s32 c;
        s32 d;
    } args;
    args.a = a0 & 0xFFFF;
    args.b = a1;
    args.c = a2;
    args.d = (s32)&D_00295AC8 | 0x20000000;
    return func_00191190(1, &args);
}
