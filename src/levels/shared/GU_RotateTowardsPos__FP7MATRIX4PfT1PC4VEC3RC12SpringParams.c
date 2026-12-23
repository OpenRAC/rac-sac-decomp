/* GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Normalizes the ground-plane offset from the object to a point, steps the
 * object's heading toward it and returns the dot product of that direction
 * with the object's facing.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/02_ryllus/LEVEL_02_013750.c.
 */

typedef struct {
    char pad0[0x20];
    float vx;
    char pad1[4];
    float vz;
    char pad2[4];
    float x;
    char pad3[4];
    float z;
} Obj;
extern float sqrtf(float x);
extern void GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(Obj *o, float *vx, float *vz, float *target, float *k);

float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(Obj *o, float *vx, float *vz, float *t, float *k)
{
    float v[3];
    float len2;
    float one = 1.0f;
    float len;
    v[0] = t[0] - o->x;
    v[1] = 0.0f;
    v[2] = t[2] - o->z;
    len2 = v[0] * v[0] + v[2] * v[2];
    if (!(len2 < 9.5367431640625e-07f)) {
        len = sqrtf(len2);
        len2 = one / len;
        v[0] = len2 * v[0];
        v[2] = len2 * v[2];
    }
    GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(o, vx, vz, v, k);
    return v[0] * o->vx + v[2] * o->vz;
}
