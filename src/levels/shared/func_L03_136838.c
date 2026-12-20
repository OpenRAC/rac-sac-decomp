/* func_L03_136838 -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances a timer and triggers two effects while it is inside a window.
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_058610.c.
 */

struct Obj {
    char pad_00[0x20];       /* 0x00: matrix at the object head */
    char sub[0x240];         /* 0x20: sub-record passed to the effect */
    int v260;                /* 0x260 */
    char pad_264[0xD54 - 0x264];
    float t;                 /* 0xD54: window timer */
};

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(void *out, void *matrix, const void *vec);
extern void func_L03_1366C8(void *buf, int a, int b, float x, float y, void *p, int c, int d);
extern char D_L03_002D8B48[];
extern char D_L03_002D8B38[];

void func_L03_136838(struct Obj *o)
{
    char buf[16];
    float t = o->t + 1.0f;
    o->t = t;
    if (t >= 5.333333492279053f && t <= 13.333333015441895f) {
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(buf, o, D_L03_002D8B48);
        func_L03_1366C8(buf, 2, 1, 2.0f, 1.0f, o->sub, o->v260, 0);
    }
    if (o->t >= 5.333333492279053f && o->t <= 13.333333015441895f) {
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(buf, o, D_L03_002D8B38);
        func_L03_1366C8(buf, 2, 1, 1.0f, 1.0f, o->sub, o->v260, 0);
    }
}
