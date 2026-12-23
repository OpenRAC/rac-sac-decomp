/* VEC_Slerp__FP4VEC4N20fb -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns one vector towards another by a fraction of the angle between them. Equal
 * directions are copied; nearly opposite ones are nudged first, so that a plane
 * of rotation exists.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const void *a, const void *b, int normalized);
extern void VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f(VEC4 *out, const VEC4 *from, const VEC4 *to, float angle);

void VEC_Slerp__FP4VEC4N20fb(VEC4 *out, VEC4 *from, VEC4 *to, float t, int normalized)
{
    float angle = VEC_AngleBetweenVectors__FPC4VEC3T0b(from, to, normalized);
    float distance = __builtin_fabsf(angle);
    float step = angle * t;
    VEC4 nudged;

    if (distance < 0.0001f) {
        out->x = from->x;
        out->y = from->y;
        out->z = from->z;
        out->w = from->w;
    } else {
        if (distance > 3.1241393f) {
            nudged.x = from->x + 0.001f;
            nudged.y = from->y + 0.001f;
            nudged.z = from->z + 0.001f;
            nudged.w = 0.0f;
            from = &nudged;
        }
        VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f(out, from, to, step);
    }
}
