/* func_00112FA8 -- 584 bytes.
 *
 * Rotates the vector from toward the vector to by the given fraction of the
 * angle between them, around the normalized cross product of the two, and
 * writes the result to out. When the squared length of the cross product is
 * below 2.384e-7, out receives a copy of to.
 *
 * Adapted from rac-sac-decomp src/levels/shared/SlerpVec3__FP4VEC3PC4VEC3T1f.c.
 */

typedef struct {
    float x, y, z;
} Vec3;

extern float sqrtf(float value);
extern float func_0017AE18(float y, float x);   /* atan2f */
extern float func_0017A9B8(float value);   /* cosf */

void func_00112FA8(float fraction, Vec3 *out, const Vec3 *from, const Vec3 *to)
{
    float ax, ay, az;
    float bx, by, bz;
    float nx, ny, nz;
    float length_squared;

    ax = from->x;
    ay = from->y;
    az = from->z;
    bx = to->x;
    by = to->y;
    bz = to->z;
    nx = ay * bz - az * by;
    ny = az * bx - ax * bz;
    nz = ax * by - ay * bx;
    length_squared = nx * nx + ny * ny + nz * nz;
    if (length_squared < 9.5367431640625e-07f) {
        *out = *to;
    } else {
        float length = sqrtf(length_squared);
        float angle = fraction * func_0017AE18(length, ax * bx + ay * by + az * bz);
        float inv = 1.0f / length;
        float ux = nx * inv;
        float uy = ny * inv;
        float uz = nz * inv;
        float cosine = func_0017A9B8(angle);
        float sine = sqrtf(1.0f - cosine * cosine);
        float projection;
        float cx, cy, cz;
        float px, py, pz;
        float dx, dy, dz;

        if (angle < 0.0f)
            sine = -sine;
        projection = ax * ux + ay * uy + az * uz;
        cx = uy * az - uz * ay;
        cy = uz * ax - ux * az;
        cz = ux * ay - uy * ax;
        px = ux * projection;
        py = uy * projection;
        pz = uz * projection;
        dx = cosine * (ax - px);
        dy = cosine * (ay - py);
        dz = cosine * (az - pz);
        out->x = px + dx + sine * cx;
        out->y = py + dy + sine * cy;
        out->z = pz + dz + sine * cz;
    }
}
