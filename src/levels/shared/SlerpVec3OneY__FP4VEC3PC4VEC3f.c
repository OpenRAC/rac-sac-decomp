/* SlerpVec3OneY__FP4VEC3PC4VEC3f -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a vector toward the Y axis by a part of the angle between the two, keeping its
 * length: 0 gives the vector itself and 1 a vector of the same length along Y. A vector that
 * already lies along the axis, in either direction, gives the unit Y vector. The part of the
 * vector along the axis of the turn (k) is always zero but for rounding; the retail code
 * computes it and adds its products too.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

extern float atan2f(float y, float x);
extern float cosf(float x);
extern float sqrtf(float x);

void SlerpVec3OneY__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *in, float t)
{
    float x = in->x;
    float y = in->y;
    float z = in->z;
    float lengthSq = z * z + x * x;
    float angle, length, c, s, inverse, nz, nx, k;

    if (lengthSq < 9.5367431640625e-07f) {
        out->x = 0.0f;
        out->y = 1.0f;
        out->z = 0.0f;
        return;
    }
    length = sqrtf(lengthSq);
    angle = t * atan2f(length, y);
    inverse = 1.0f / length;
    nz = z * inverse;
    nx = x * inverse;
    c = cosf(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f) {
        s = -s;
    }
    k = z * nx - x * nz;
    out->x = c * (x + nz * k) - s * y * nx - nz * k;
    out->y = c * y + s * length;
    out->z = c * (z - nx * k) - s * y * nz + nx * k;
}
