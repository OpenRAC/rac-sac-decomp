/* GBEnergy_TestCircle__FPC4VEC2N20f -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a circle on the ground touches the segment that starts at a
 * point and runs along a vector.
 */

typedef struct VEC2 {
    float x, y;
} __attribute__((aligned(16))) VEC2;

typedef struct VEC3 {
    float x, y, z;
} __attribute__((aligned(16))) VEC3;

static __inline__ void Subtract(VEC2 *out, const VEC2 *a, const VEC2 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
}

static __inline__ void MoveAlong(VEC2 *out, const VEC2 *from, const VEC2 *dir, float t)
{
    out->x = from->x + dir->x * t;
    out->y = from->y + dir->y * t;
}

static __inline__ float Dot(const VEC2 *a, const VEC2 *b)
{
    return a->x * b->x + a->y * b->y;
}

static __inline__ float LengthSquared(const VEC2 *v)
{
    return v->x * v->x + v->y * v->y;
}

static __inline__ float FlatDistanceSquared(const VEC2 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->z;

    return dx * dx + dy * dy;
}

int GBEnergy_TestCircle__FPC4VEC2N20f(const VEC2 *delta, const VEC2 *start, const VEC2 *center, float radius)
{
    VEC2 toCenter;
    VEC2 nearest;
    VEC3 world;                 /* the nearest point at the height of the bolts */
    float t;

    if (__builtin_fabsf(delta->x) <= 0.001f && __builtin_fabsf(delta->y) <= 0.001f) {
        return 0;
    }
    Subtract(&toCenter, center, start);
    t = Dot(delta, &toCenter) / LengthSquared(delta);
    if (t >= 0.0f && t <= 1.0f) {
        MoveAlong(&nearest, start, delta, t);
        world.x = nearest.x;
        world.y = 0.25f;
        world.z = nearest.y;
        if (FlatDistanceSquared(center, &world) <= radius * radius) {
            return 1;
        }
    }
    return 0;
}
