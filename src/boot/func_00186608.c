/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/0011D878.c.
 * Preserve the upstream notices accompanying the C source. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef short s16;
typedef int s32;

/* cflags: -fno-opt-stack */
typedef struct Type1 {
    s8 *f0;
    s32 f4;
    u32 f8;
    u16 fC;
    s16 fE;
    s8 *f10;
    u32 f14;
    u8 pad18[0x3C];
    struct _reent *f54;
} Type1;

extern struct _reent *D_001CF8E4;

u32 func_0018A2F0(Type1 *, s8 *, u8 *);

// Formats the varargs into arg0 (at most arg1 bytes); returns the length.
u32 func_00186608(s8 *arg0, u32 arg1, s8 *arg2, ...) {
    Type1 s;
    u8 *ap;
    s32 n;

    s.fC = 0x208;
    s.f0 = arg0;
    s.f10 = arg0;
    s.f54 = D_001CF8E4;
    s.f8 = arg1;
    s.f14 = arg1;
    /* Five 8-byte argument slots precede next_arg, starting at the saved a3. */
    ap = (u8 *)__builtin_next_arg(arg2) - 0x28;
    n = func_0018A2F0(&s, arg2, ap);
    if (n < arg1) {
        *s.f0 = 0;
    } else if (arg1 < n) {
        n = -1;
    }
    return n;
}
