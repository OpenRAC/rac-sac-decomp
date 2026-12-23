/* GU_ClosestPointOnPathToPoint__FP4VEC3PC5CurvePC4VEC3PiPfT2PCf -- 844 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the point of a path nearest to a given point, with its segment and the
 * distance along it, optionally only at segments that run along a direction and
 * only within a largest squared distance.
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

extern float fabsf(float x);

/* Clamps to the range from 0 to 1 without branching. */
static __inline__ float Clamp01(float t)
{
    t = t + fabsf(t);
    return (t + 2.0f - fabsf(2.0f - t)) * 0.25f;
}

static __inline__ void MulAdd(VEC3 *out, const VEC3 *a, const VEC3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ float PointDistanceSq(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

int GU_ClosestPointOnPathToPoint__FP4VEC3PC5CurvePC4VEC3PiPfT2PCf(VEC3 *out, const Curve *path,
    const VEC3 *point, int *segment, float *distance, const VEC3 *direction,
    const float *maxDistSq)
{
    VEC3 bestPoint;
    float bestDistSq = 1.0e30f;
    float bestT;
    int best = -1;
    int side = -1;
    const VEC4 *points = path->points;
    int i;

    for (i = 0; i < path->pointCount - 1; i++) {
        const VEC3 *b = (const VEC3 *)&points[i + 1];
        const VEC3 *a = (const VEC3 *)&points[i];
        VEC3 closest;
        float t = MU_ClosestPointOnLineToPoint_uc__FP4VEC3PC4VEC3N21(&closest, a, b, point);
        int newSide = t >= 0.0f ? 1 : 0;
        int turned = side != newSide;

        side = newSide;
        if ((t >= 0.0f && t <= 1.0f) || turned) {
            VEC3 along;
            VEC3 onPath;
            float distSq;

            t = Clamp01(t);
            Sub(&along, b, a);
            MulAdd(&onPath, a, &along, t);
            distSq = PointDistanceSq(point, &onPath);
            if (distSq < bestDistSq) {
                if (direction != 0 && Along(a, b, direction) <= 0.0f)
                    continue;
                if (maxDistSq != 0 && DistanceSq(&closest, point) > *maxDistSq)
                    continue;
                bestPoint = closest;
                bestDistSq = distSq;
                bestT = t;
                best = i;
            }
        }
    }
    if (best == -1)
        return 0;
    *segment = best;
    *distance = path->lengths[best] * bestT;
    Copy(out, &bestPoint);
    return 1;
}
