/* NavCollision_Move__FP12NavCollisionP7MATRIX4P4VEC3PC18NavCollisionParamsP17NavCollisionFloorP15CollSurfaceInfo -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1CDFE0.c (commit 3470a58cb).
 */

typedef struct Obj Obj;
typedef struct Cfg Cfg;

extern int func_L03_132C20(Obj *, float *, float *, float *, int, Cfg *, int);
extern int func_L03_133DC8(Obj *, int, float *, Cfg *, int);

int NavCollision_Move__FP12NavCollisionP7MATRIX4P4VEC3PC18NavCollisionParamsP17NavCollisionFloorP15CollSurfaceInfo(Obj *o, int p1, float *dir, Cfg *cfg, int p4, int p5)
{
    float v[2][4];

    func_L03_132C20(o, dir, v[0], v[1], p1, cfg, p5);
    return func_L03_133DC8(o, p1, dir, cfg, p4);
}
