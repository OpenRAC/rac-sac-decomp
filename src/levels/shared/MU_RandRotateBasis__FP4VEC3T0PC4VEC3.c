/* MU_RandRotateBasis__FP4VEC3T0PC4VEC3 -- 632 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds two unit vectors perpendicular to an axis, rotated by a random angle.
 */
typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

void MU_RandRotateBasis__FP4VEC3T0PC4VEC3(VEC3 *out1, VEC3 *out2, const VEC3 *axis)
{
    float *o1 = (float *)out1;
    float *o2 = (float *)out2;
    const float *n = (const float *)axis;
    float theta;
    float c;
    float s;
    float a;
    float b;
    float nx;
    float ny;
    float nz;
    float len2;
    float inv;
    float inv2;
    float t1;
    float t2;

    theta = (float)rand() * 2.92583624e-09f - 3.14159274f;
    c = cosf(theta);
    s = sqrtf(1.0f - c * c);
    if (theta < 0.0f)
        s = -s;
    nz = n[2];
    a = s;
    nx = n[0];
    b = c;
    len2 = nx * nx + nz * nz;
    ny = n[1];
    if (len2 > 9.53674316e-07f) {
        inv = 1.0f / sqrtf(len2);
        t1 = ny * nx;
        t2 = ny * nz;
        a = a * inv;
        b = b * inv;
        o1[0] = b * nz - a * t1;
        o1[2] = -a * t2 - b * nx;
        o1[1] = a * len2;
        o2[0] = -a * nz - b * t1;
        o2[1] = b * len2;
        o2[2] = a * nx - b * t2;
    } else {
        len2 = ny * ny + nz * nz;
        inv2 = 1.0f / sqrtf(len2);
        a = s * inv2;
        b = c * inv2;
        o1[1] = a * nz - b * (nx * ny);
        o1[2] = -a * ny - b * (nx * nz);
        o1[0] = b * len2;
        o2[0] = -a * len2;
        o2[1] = a * (nx * ny) + b * nz;
        o2[2] = a * (nx * nz) - b * ny;
    }
}
