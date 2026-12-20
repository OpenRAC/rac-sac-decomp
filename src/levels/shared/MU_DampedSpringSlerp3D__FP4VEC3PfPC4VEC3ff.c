/* MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff -- 516 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0E5BB8.c (commit 3470a58cb).
 */

typedef struct {
    float x, y, z;
} Vec3;

extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern float cosf(float x);
extern void RotateVec3__FP4VEC3PC4VEC3T1ff(Vec3 *cur, Vec3 *tgt, Vec3 *axis, float s, float c);

void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(Vec3 *cur, float *state, Vec3 *tgt, float a, float b)
{
    Vec3 c;
    Vec3 axis;
    float len, inv, dot, ang, t, w, cs, sn;

    c.x = tgt->y * cur->z - tgt->z * cur->y;
    c.y = tgt->z * cur->x - tgt->x * cur->z;
    c.z = tgt->x * cur->y - tgt->y * cur->x;
    len = c.x * c.x + c.y * c.y + c.z * c.z;
    if (len < 1.0000001e-06f) {
        state[0] = 0.0f;
        *cur = *tgt;
        return;
    }
    len = sqrtf(len);
    dot = tgt->x * cur->x + tgt->y * cur->y + tgt->z * cur->z;
    ang = atan2f(len, dot);
    t = (state[0] + ang * a) * b;
    w = t + ang * b;
    state[0] = t - w * a;
    if (w < 0.0f) {
        state[0] = 0.0f;
        *cur = *tgt;
        return;
    }
    inv = 1.0f / len;
    axis.x = inv * c.x;
    axis.y = inv * c.y;
    axis.z = inv * c.z;
    cs = cosf(w);
    sn = sqrtf(1.0f - cs * cs);
    RotateVec3__FP4VEC3PC4VEC3T1ff(cur, tgt, &axis, sn, cs);
}
