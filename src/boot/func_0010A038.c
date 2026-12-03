typedef struct { float x; float y; float z; } Vec3;
typedef struct { float m[4][3]; } Mat43;

void func_0010A038(Vec3 *out, Mat43 *mat, float v0, float v1, float v2)
{
    float a00 = mat->m[0][0], a01 = mat->m[0][1], a02 = mat->m[0][2];
    float a10 = mat->m[1][0], a11 = mat->m[1][1], a12 = mat->m[1][2];
    float a20 = mat->m[2][0], a21 = mat->m[2][1], a22 = mat->m[2][2];
    float a30 = mat->m[3][0], a31 = mat->m[3][1], a32 = mat->m[3][2];
    float x = v0 * a00 + v1 * a10 + v2 * a20 + a30;
    float y = v0 * a01 + v1 * a11 + v2 * a21 + a31;
    float z = v0 * a02 + v1 * a12 + v2 * a22 + a32;
    out->x = x;
    out->y = y;
    out->z = z;
}
