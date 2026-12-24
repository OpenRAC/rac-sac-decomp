/* GU_ClosestPointOnPathToPoint_slow__FP4VEC3P5CurvePC4VEC3T2PfPiT4 -- 696 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the point of a path nearest to a given point, looking at every segment and
 * corner, optionally only at segments that run along a direction. Improves on
 * the squared distance passed in and returns 1 when it found a nearer point.
 *
 * The parameter t is set to zero before the loop although every pass assigns it
 * before reading it; the retail code stores that zero too.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Curve {
    char pad_00[4];
    VEC4 *points;                   /* 0x04 */
    float *lengths;                 /* 0x08 */
    char pad_0C[8];
    unsigned short pointCount;      /* 0x14 */
} Curve;

extern float MU_ClosestPointOnLineToPoint_uc__FP4VEC3PC4VEC3N21(VEC3 *out, const VEC3 *a,
    const VEC3 *b, const VEC3 *point);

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

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float DistanceSq(const VEC3 *a, const VEC3 *b)
{
    VEC3 d;

    Sub(&d, a, b);
    return Dot(&d, &d);
}

/* How far the segment from a to b runs along a direction. */
static __inline__ float Along(const VEC3 *a, const VEC3 *b, const VEC3 *direction)
{
    VEC3 d;

    Sub(&d, b, a);
    return Dot(&d, direction);
}

static __inline__ int IsPositive(float v)
{
    return v >= 0.0f;
}

static __inline__ const float *Clamp(const float *v, const float *lo, const float *hi)
{
    return *v < *lo ? lo : (*hi < *v ? hi : v);
}

static __inline__ float Clamp01(const float *v)
{
    float lo = 0.0f;
    float hi = 1.0f;

    return *Clamp(v, &lo, &hi);
}

int GU_ClosestPointOnPathToPoint_slow__FP4VEC3P5CurvePC4VEC3T2PfPiT4(VEC3 *out, Curve *path,
    const VEC3 *point, const VEC3 *direction, float *bestDistSq, int *segment, float *fraction)
{
    int last = path->pointCount - 1;
    const VEC4 *points = path->points;
    int found = 0;
    int best = 0;
    int passed = 0;
    float t = 0.0f;
    int i;

    for (i = 0; i < last; i++) {
        const VEC3 *b = (const VEC3 *)&points[i + 1];
        const VEC3 *a = (const VEC3 *)&points[i];
        VEC3 closest;

        t = MU_ClosestPointOnLineToPoint_uc__FP4VEC3PC4VEC3N21(&closest, a, b, point);
        if ((t >= 0.0f && t <= 1.0f) || (passed && t < 0.0f) || (i == last - 1 && t > 1.0f)
            || (i == 0 && t < 0.0f)) {
            float distSq;

            if (direction != 0 && Along(a, b, direction) <= 0.0f)
                continue;
            distSq = DistanceSq(&closest, point);
            if (distSq > *bestDistSq)
                continue;
            *bestDistSq = distSq;
            Copy(out, &closest);
            if (fraction != 0)
                *fraction = Clamp01(&t);
            best = i;
            found = 1;
        }
        passed = IsPositive(t);
    }
    if (!found)
        return 0;
    if (segment != 0)
        *segment = best;
    return 1;
}
