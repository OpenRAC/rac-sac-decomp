/* SlerpVec3OneX__FP4VEC3PC4VEC3f -- 440 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a vector towards the world X axis by a fraction of the angle between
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

void SlerpVec3OneX__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *in, float t)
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
    angle = t * atan2f(length, x);
    inv = 1.0f / length;
    sideZ = z * inv;
    sideY = y * inv;
    c = cosf(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f) {
        s = -s;
    }

    along = y * sideZ - z * sideY;
    out->x = c * x + s * length;
    out->y = c * (y - sideZ * along) - s * sideY * x + sideZ * along;
    out->z = c * (z + sideY * along) - s * sideZ * x - sideY * along;
}
