/* func_00106F08 -- 312 bytes.
 *
 * Builds the 3x3 matrix that rotates by an angle around a unit axis.
 *
 * Adapted from rac-sac-decomp src/levels/shared/VEC_ConstructRotAxisMat3__FP7MATRIX3ffff.c.
 */

typedef struct MATRIX3 {
    float m[9];
} MATRIX3;

extern float func_0017A9B8(float x);   /* cosf */
extern float sqrtf(float x);

void func_00106F08(MATRIX3 *out, float x, float y, float z, float angle)
{
    float c;
    float s;
    float t;
    float xs;
    float ys;
    float zs;
    float tx;
    float ty;
    float tz;
    float xy;
    float xz;
    float yz;

    c = func_0017A9B8(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f) {
        s = -s;
    }
    t = 1.0f - c;
    ys = s * y;
    zs = s * z;
    xs = s * x;
    tx = t * x;
    ty = t * y;
    tz = t * z;
    xz = tx * z;
    xy = tx * y;
    yz = ty * z;
    out->m[0] = tx * x + c;
    out->m[1] = xy + zs;
    out->m[2] = xz - ys;
    out->m[3] = xy - zs;
    out->m[4] = ty * y + c;
    out->m[5] = yz + xs;
    out->m[6] = xz + ys;
    out->m[7] = yz - xs;
    out->m[8] = tz * z + c;
}
