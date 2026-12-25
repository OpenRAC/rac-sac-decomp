/* func_00112A80 -- 440 bytes.
 *
 * Turns a vector towards the world X axis by a fraction of the angle between
 * them. A vector that already lies on the axis gives the axis itself.
 *
 * Adapted from rac-sac-decomp src/levels/shared/SlerpVec3OneX__FP4VEC3PC4VEC3f.c.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

extern float sqrtf(float x);
extern float func_0017AE18(float y, float x);   /* atan2f */
extern float func_0017A9B8(float x);   /* cosf */

void func_00112A80(VEC3 *out, const VEC3 *in, float t)
{
    float x = in->x;
    float y = in->y;
    float z = in->z;
    float lengthSq = z * z + y * y;
    float length;
    float angle;
    float inv;
    float sideZ;
    float sideY;
    float c;
    float s;
    float along;

    if (lengthSq < 9.53674316e-07f) {
        out->x = 1.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        return;
    }

    length = sqrtf(lengthSq);
    angle = t * func_0017AE18(length, x);
    inv = 1.0f / length;
    sideZ = z * inv;
    sideY = y * inv;
    c = func_0017A9B8(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f) {
        s = -s;
    }

    along = y * sideZ - z * sideY;
    out->x = c * x + s * length;
    out->y = c * (y - sideZ * along) - s * sideY * x + sideZ * along;
    out->z = c * (z + sideY * along) - s * sideZ * x - sideY * along;
}
