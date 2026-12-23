/* IntersectSweptSphereWithSphereAllowDepenetration__FPfP4VEC3T1PC4VEC3T3ffT3f
 * -- 564 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Intersects a ray with a sphere whose radius is enlarged by a second radius.
 * On a hit it stores the travel parameter, the contact point and the outward
 * unit normal and returns 1; without a hit it returns 0. The contact point
 * lies on a sphere of the second radius around the center, or is the ray
 * point itself when that point is already inside; a degenerate normal becomes
 * straight up.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_0E29F0.c.
 */

typedef struct V3 {
    float x;
    float y;
    float z;
} V3;

extern float sqrtf(float x);
extern int IntersectSweptSphereWithSphereAllowDepenetration__FPfPC4VEC3T1ffT1f(float *t, V3 *origin, V3 *dir, float tMax, V3 *center, float sphereRadius, float radius);

int IntersectSweptSphereWithSphereAllowDepenetration__FPfP4VEC3T1PC4VEC3T3ffT3f(float *tOut, V3 *hit, V3 *normal, V3 *origin, V3 *dir, float tMax, V3 *center,
                float sphereRadius, float radius)
{
    float t;
    float px;
    float py;
    float pz;
    float cx;
    float cy;
    float cz;
    float dx;
    float dy;
    float dz;
    float d2;

    if (IntersectSweptSphereWithSphereAllowDepenetration__FPfPC4VEC3T1ffT1f(&t, origin, dir, tMax, center, sphereRadius, radius) != 0) {
        px = origin->x + dir->x * t;
        py = origin->y + dir->y * t;
        pz = origin->z + dir->z * t;
        cx = center->x;
        cy = center->y;
        cz = center->z;
        dx = px - cx;
        dy = py - cy;
        dz = pz - cz;
        d2 = dx * dx + dy * dy + dz * dz;
        if (radius * radius < d2) {
            float inv = 1.0f / sqrtf(d2);
            float nx = dx * inv;
            float ny = dy * inv;
            float nz = dz * inv;

            hit->x = cx + radius * nx;
            hit->y = cy + radius * ny;
            hit->z = cz + radius * nz;
            normal->x = nx;
            normal->y = ny;
            normal->z = nz;
        } else {
            hit->x = px;
            hit->y = py;
            hit->z = pz;
            if (d2 > 9.5367431640625e-07f) {
                float inv = 1.0f / sqrtf(d2);

                normal->x = dx * inv;
                normal->y = dy * inv;
                normal->z = dz * inv;
            } else {
                normal->x = 0.0f;
                normal->y = 1.0f;
                normal->z = 0.0f;
            }
        }
        *tOut = t;
        return 1;
    }
    return 0;
}
