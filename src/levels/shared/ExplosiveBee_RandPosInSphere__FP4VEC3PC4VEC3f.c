/* ExplosiveBee_RandPosInSphere__FP4VEC3PC4VEC3f -- 444 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes a random point inside a sphere around a center.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_1713F0.c (LEVEL_01:0x1713F0).
 */
typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

void ExplosiveBee_RandPosInSphere__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *center, float radius)
{
    float v[3];
    float phi;
    float c;
    float s;
    float t;
    float k;

    v[2] = (float)rand() * 9.313225746154785e-10f - 1.0f;
    phi = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    c = cosf(phi);
    s = sqrtf(1.0f - c * c);
    if (phi < 0.0f) s = -s;
    t = sqrtf(1.0f - v[2] * v[2]);
    v[0] = c * t;
    v[1] = s * t;
    k = (float)rand() * 4.656612873077393e-10f * radius;
    v[0] = v[0] * k;
    v[1] = v[1] * k;
    v[2] = v[2] * k;
    out->x = center->x + v[0];
    out->y = center->y + v[1];
    out->z = center->z + v[2];
}
