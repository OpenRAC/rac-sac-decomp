/* func_00106BD8 -- 340 bytes.
 *
 * Builds the 4x4 rotation of an angle around the unit axis (x, y, z).
 *
 * Adapted from rac-sac-decomp src/levels/shared/VEC_ConstructRotAxisMat4__FP7MATRIX4ffff.c.
 */

extern float func_0017A9B8(float x);   /* cosf */
extern float sqrtf(float x);

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

void func_00106BD8(MATRIX4 *out, float x, float y, float z, float angle)
{
    float c;
    float s;
    float t;
    float xs, ys, zs;
    float tx, ty, tz;
    float xy, xz, yz;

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
    out->m[0][0] = tx * x + c;
    out->m[0][1] = xy + zs;
    out->m[0][2] = xz - ys;
    out->m[1][0] = xy - zs;
    out->m[1][1] = ty * y + c;
    out->m[1][2] = yz + xs;
    out->m[2][0] = xz + ys;
    out->m[2][2] = tz * z + c;
    out->m[2][1] = yz - xs;
    out->m[0][3] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][3] = 0.0f;
    out->m[3][0] = 0.0f;
    out->m[3][1] = 0.0f;
    out->m[3][2] = 0.0f;
    out->m[3][3] = 1.0f;
}
