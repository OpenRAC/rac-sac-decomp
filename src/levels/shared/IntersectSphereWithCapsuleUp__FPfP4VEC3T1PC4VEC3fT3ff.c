/* IntersectSphereWithCapsuleUp__FPfP4VEC3T1PC4VEC3fT3ff -- 480 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a sphere against an upright capsule and returns the penetration depth, hit point and normal.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_11DB30.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
extern VEC3 G_AtVector;
extern float sqrtf(float x);

int IntersectSphereWithCapsuleUp__FPfP4VEC3T1PC4VEC3fT3ff(float *depth, VEC3 *hit, VEC3 *normal,
                                                          const VEC3 *p, float r1, const VEC3 *q,
                                                          float r2, float h)
{
    float dx;
    float dy;
    float dz;
    float dist;
    float s;
    float len;
    float inv;
    float pen;
    float nx;
    float ny;
    float nz;
    float px;
    float py;
    float pz;

    px = p->x;
    py = p->y;
    pz = p->z;
    dx = px - q->x;
    dz = pz - q->z;
    dy = py - q->y;
    if (h < dy)
        dy = dy - h;
    else if (dy > 0.0f)
        dy = 0.0f;
    dist = dx * dx + dy * dy + dz * dz;
    s = r1 + r2;
    if (s * s <= dist)
        return 0;
    if (dist < 9.5367431640625e-07f) {
        normal->x = G_AtVector.x;
        normal->y = G_AtVector.y;
        normal->z = G_AtVector.z;
        hit->x = p->x;
        hit->y = p->y;
        hit->z = p->z;
        *depth = 0.0f;
    } else {
        len = sqrtf(dist);
        pen = (len - r2 + __builtin_fabsf(len - r2)) * 0.5f;
        inv = 1.0f / len;
        nx = dx * inv;
        ny = dy * inv;
        nz = dz * inv;
        *depth = pen;
        hit->x = px - nx * pen;
        hit->y = py - ny * pen;
        hit->z = pz - nz * pen;
        normal->x = nx;
        normal->y = ny;
        normal->z = nz;
    }
    return 1;
}
