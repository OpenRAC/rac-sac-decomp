/* func_0010A548 -- 260 bytes.
 *
 * Turns one vector towards another by a fraction of the angle between them. Equal
 * directions are copied; nearly opposite ones are nudged first, so that a plane
 * of rotation exists.
 *
 * Adapted from rac-sac-decomp src/levels/shared/VEC_Slerp__FP4VEC4N20fb.c.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

extern float func_00106790(const void *a, const void *b, int normalized);
extern void func_0010A418(VEC4 *out, const VEC4 *from, const VEC4 *to, float angle);

void func_0010A548(VEC4 *out, VEC4 *from, VEC4 *to, float t, int normalized)
{
    float angle = func_00106790(from, to, normalized);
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
        func_0010A418(out, from, to, step);
    }
}
