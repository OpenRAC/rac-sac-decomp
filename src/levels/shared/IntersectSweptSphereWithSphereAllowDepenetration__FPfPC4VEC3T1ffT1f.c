/* IntersectSweptSphereWithSphereAllowDepenetration__FPfPC4VEC3T1ffT1f -- 476 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a sphere moving along a direction against a resting sphere and stores the distance
 * to the contact. When the two already overlap, only a motion that goes deeper counts as a
 * hit, so that a sphere can always move out of another. The offset of the two centres is
 * also stored in a vector in memory that is not read again.
 *
 * Adapted from rac-sac-decomp src/levels/shared/IntersectRayWithSphere__FPfPC4VEC3T1fT1f.c.
 */

typedef struct VEC3 {
    float x;                                    /* 0x0 */
    float y;                                    /* 0x4 */
    float z;                                    /* 0x8 */
} VEC3;

extern float sqrtf(float x);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ unsigned char IntersectRay(float *out, const VEC3 *start, const VEC3 *dir, float maxT, const VEC3 *center, float radiusSq)
{
    float px = start->x;
    float py = start->y;
    float pz = start->z;
    float vx = dir->x;
    float vy = dir->y;
    float vz = dir->z;
    float cx = center->x;
    float cy = center->y;
    float cz = center->z;
    float dx = px - cx;
    float dy = py - cy;
    float dz = pz - cz;
    float b = vx * dx + vy * dy + vz * dz;
    float lengthSq = dx * dx + dy * dy + dz * dz;
    float disc = b * b + radiusSq - lengthSq;
    float root, t;

    if (disc < 0.0f)
        return 0;
    root = sqrtf(disc);
    t = -root - b;
    if (maxT < t)
        return 0;
    if (t >= 0.0f) {
        *out = t;
        return 1;
    }
    if (b <= root) {
        *out = 0.0f;
        return 1;
    }
    return 0;
}

int IntersectSweptSphereWithSphereAllowDepenetration__FPfPC4VEC3T1ffT1f(float *out, const VEC3 *start, const VEC3 *dir, float maxT, float radius, const VEC3 *center, float centerRadius)
{
    float reach = radius + centerRadius;
    int hit = IntersectRay(out, start, dir, maxT, center, reach * reach);

    if (hit && *out == 0.0f) {
        VEC3 offset;

        Subtract(&offset, start, center);
        hit = Dot(&offset, dir) < 0.0f;
    }
    return hit;
}
