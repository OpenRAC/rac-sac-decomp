/* IntersectSweptSphereWithSphere__FPfPC4VEC3T1ffT1f -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Intersects a ray with a sphere whose radius is the sum of the two given
 * radii. Returns 1 and stores the entry distance when it is not negative and
 * not above the limit; stores 0 and returns 1 when the ray starts inside the
 * sphere; returns 0 when the ray misses or the entry is too far.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_0E28C0.c.
 */

typedef struct V3 {
    float x;
    float y;
    float z;
} V3;

extern float sqrtf(float x);

int IntersectSweptSphereWithSphere__FPfPC4VEC3T1ffT1f(float *t_out, V3 *origin, V3 *dir, float t_max, V3 *center, float sphere_radius, float radius)
{
    float sum = sphere_radius + radius;
    float sum2 = sum * sum;
    float px;
    float py;
    float pz;
    float dx;
    float dy;
    float dz;
    float along;
    float dist2;
    float disc;
    float root;
    float t;

    px = origin->x;
    py = origin->y;
    pz = origin->z;
    dx = px - center->x;
    dy = py - center->y;
    dz = pz - center->z;
    along = dir->x * dx + dir->y * dy + dir->z * dz;
    dist2 = dx * dx + dy * dy + dz * dz;
    disc = along * along + sum2 - dist2;
    if (disc < 0.0f)
        return 0;
    root = sqrtf(disc);
    t = -root - along;
    if (t_max < t)
        return 0;
    if (t >= 0.0f) {
        *t_out = t;
        return 1;
    }
    if (!(along <= root))
        return 0;
    *t_out = 0.0f;
    return 1;
}
