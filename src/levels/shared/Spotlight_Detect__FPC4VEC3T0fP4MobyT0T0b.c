/* Spotlight_Detect__FPC4VEC3T0fP4MobyT0T0b -- 804 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a spotlight sees either of two points: a point counts when it
 * lies within the cone and the ray to it is clear. A light at one of the points
 * always sees it. The end repeats one result: it returns 0 whether or not a
 * point was in the cone.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct Moby Moby;

extern float sqrtf(float x);
extern int Spotlight_RayCheck__FPC4VEC3T0fP4Moby(const VEC3 *origin, const VEC3 *dir, float length, Moby *moby);
extern int Spotlight_RayCheckNoEnvironment__FPC4VEC3T0fP4Moby(const VEC3 *origin, const VEC3 *dir, float length, Moby *moby);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Normalize(VEC3 *v)
{
    float lengthSq = Dot(v, v);
    float length;
    float inv;

    if (lengthSq < 9.5367432e-07f) {
        return 0.0f;
    }
    length = sqrtf(lengthSq);
    inv = 1.0f / length;
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
    return length;
}

static __inline__ int RayCheck(const VEC3 *origin, const VEC3 *dir, float length, Moby *moby, int ignoreEnvironment)
{
    if (!ignoreEnvironment) {
        return Spotlight_RayCheck__FPC4VEC3T0fP4Moby(origin, dir, length, moby);
    } else {
        return Spotlight_RayCheckNoEnvironment__FPC4VEC3T0fP4Moby(origin, dir, length, moby);
    }
}

int Spotlight_Detect__FPC4VEC3T0fP4MobyT0T0b(const VEC3 *origin, const VEC3 *axis, float minCosine, Moby *moby,
                                             const VEC3 *high, const VEC3 *low, int ignoreEnvironment)
{
    int inCone = 0;
    VEC3 toLow;
    VEC3 toHigh;
    float length;

    Sub(&toLow, low, origin);
    length = Normalize(&toLow);
    if (length <= 1e-5f * 1e-5f) {
        return 1;
    }
    if (Dot(&toLow, axis) >= minCosine) {
        inCone = 1;
        if (RayCheck(origin, &toLow, length, moby, ignoreEnvironment)) {
            return 1;
        }
    }
    Sub(&toHigh, high, origin);
    length = Normalize(&toHigh);
    if (length <= 1e-5f * 1e-5f) {
        return 1;
    }
    if (Dot(&toHigh, axis) >= minCosine) {
        inCone = 1;
        if (RayCheck(origin, &toHigh, length, moby, ignoreEnvironment)) {
            return 1;
        }
    }
    if (inCone) {
        return 0;
    }
    return 0;
}
