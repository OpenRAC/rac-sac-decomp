/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/00127D58.c.
 * Preserve the upstream notices accompanying the C source. */

typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

/* cflags: -G0 */
extern s32 func_00191190(s32, void *);

typedef struct { s32 a; s32 b; u32 c; } Args;

s32 func_0019C8D8(s32 a, s32 b, u16 c) {
    Args t;
    t.a = a;
    t.b = b;
    t.c = c;
    return func_00191190(-6, &t);
}
