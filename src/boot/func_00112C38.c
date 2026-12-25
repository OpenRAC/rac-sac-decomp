/* func_00112C38 -- 436 bytes.
 *
 * Turns a vector towards the world Y axis by a fraction of the angle between
 * them. A vector that already lies on the axis gives the axis itself.
 *
 * Adapted from rac-sac-decomp src/levels/shared/SlerpVec3OneZ__FP4VEC3PC4VEC3f.c.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

extern float sqrtf(float x);
extern float func_0017AE18(float y, float x);   /* atan2f */
extern float func_0017A9B8(float x);   /* cosf */

void func_00112C38(VEC3 *out, const VEC3 *in, float t)
{
    float x = in->x;
    float y = in->y;
    float z = in->z;
    float lengthSq = z * z + x * x;
    float length;
    float angle;
    float inv;
    float sideZ;
    float sideX;
    float along;
    float c;
    float s;

    if (lengthSq < 9.53674316e-07f) {
        out->x = 0.0f;
        out->y = 1.0f;
        out->z = 0.0f;
        return;
    }

    length = sqrtf(lengthSq);
    angle = t * func_0017AE18(length, y);
    inv = 1.0f / length;
    sideZ = z * inv;
    sideX = x * inv;
    c = func_0017A9B8(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f) {
        s = -s;
    }

    along = z * sideX - x * sideZ;
    out->x = c * (x + sideZ * along) - s * y * sideX - sideZ * along;
    out->y = c * y + s * length;
    out->z = c * (z - sideX * along) - s * y * sideZ + sideX * along;
}
