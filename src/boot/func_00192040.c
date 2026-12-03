/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/00127DC8.c.
 * Preserve the upstream notices accompanying the C source. */

typedef int s32;

/* cflags: -G0 */
typedef struct { s32 f0; s32 f4; s32 *f8; s32 *fC; s32 pad[2]; } Obj;
extern Obj D_0028F880;

Obj *func_00192040(s32 v) {
    D_0028F880.f0 = v;
    D_0028F880.f4 = 0;
    D_0028F880.fC = D_0028F880.pad;
    D_0028F880.f8 = D_0028F880.pad;
    return &D_0028F880;
}
