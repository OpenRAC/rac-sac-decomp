/* SlerpVec3OneZ__FP4VEC3PC4VEC3f -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a vector towards the world Z axis by a fraction of the angle between
 * them. A vector that already lies on the axis gives the axis itself.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern float cosf(float x);

void SlerpVec3OneZ__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *in, float t)
{
    float x = in->x;
    float y = in->y;
    float z = in->z;
    float lengthSq = y * y + x * x;
    float length;
    float angle;
    float inv;
    float sideY;
    float sideX;
    float c;
    float s;
    float along;

    if (lengthSq < 9.53674316e-07f) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 1.0f;
        return;
    }

    length = sqrtf(lengthSq);
    angle = t * atan2f(length, z);
    inv = 1.0f / length;
    sideY = y * inv;
    sideX = x * inv;
    c = cosf(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f) {
        s = -s;
    }

    along = x * sideY - y * sideX;
    out->x = c * (x - sideY * along) - s * z * sideX + sideY * along;
    out->y = c * (y + sideX * along) - s * z * sideY - sideX * along;
    out->z = c * z + s * length;
}
