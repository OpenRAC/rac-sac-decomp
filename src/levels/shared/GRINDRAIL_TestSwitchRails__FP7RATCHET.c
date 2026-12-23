/* GRINDRAIL_TestSwitchRails__FP7RATCHET -- 704 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for the nearest parallel rail on the side the player leans to and, when one
 * is in reach, makes it the current rail. Returns whether it switched.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct VEC4 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
    float w; /* 0xC */
} VEC4;

typedef struct Curve {
    int unk_00;
    VEC4 *points;         /* 0x04 */
    char pad_08[0xC];
    unsigned short count; /* 0x14 */
} Curve;

typedef struct GrindRailParams {
    char pad_00[0x10];
    Curve *mainPath;  /* 0x10 */
    int unk_14;
    Curve *paths[20]; /* 0x18 */
} GrindRailParams;

typedef struct Moby {
    char pad_00[0x54];
    GrindRailParams *params; /* 0x54 */
} Moby;

typedef struct RATCHET {
    VEC4 side;            /* 0x000 */
    char pad_010[0x10];
    VEC4 forward;         /* 0x020 */
    VEC3 pos;             /* 0x030 */
    char pad_03C[0xCC0];
    int segment;          /* 0xCFC */
    float segmentPos;     /* 0xD00 */
    float segmentStart;   /* 0xD04 */
    float pathPos;        /* 0xD08 */
    char pad_D0C[0xC];
    Moby *rail;           /* 0xD18 */
    char pad_D1C[0x20];
    int pathIndex;        /* 0xD3C */
    char pad_D40[0x18];
    int lean;             /* 0xD58, 0 none, 1 left, 2 right */
} RATCHET;

extern int GU_ClosestPointOnPathToPoint__FP4VEC3PC5CurvePC4VEC3PiPfT2PCf(VEC3 *out, const Curve *path,
    const VEC3 *point, int *segment, float *segmentPos, const VEC3 *direction, const float *maxDistanceSq);
extern float func_L03_135238(const Curve *path, int segment, float t);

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

int GRINDRAIL_TestSwitchRails__FP7RATCHET(RATCHET *self)
{
    GrindRailParams *params;
    float bestDistanceSq;
    float bestSegmentPos;
    int bestSegment;
    int bestPath;
    int count;
    int i;

    if (!self->rail) {
        return 0;
    }
    params = self->rail->params;
    count = 19;
    if (self->pathIndex >= 0) {
        count = 20;
    }
    bestDistanceSq = 36.0f;
    bestPath = -1;
    bestSegmentPos = 1.0e9f;
    bestSegment = -1;
    for (i = 0; i < count; i++) {
        if (params->paths[i] && i != self->pathIndex) {
            VEC3 closest;
            VEC3 offset;
            VEC3 direction;
            int segment;
            float segmentPos;
            float distanceSq;

            if (GU_ClosestPointOnPathToPoint__FP4VEC3PC5CurvePC4VEC3PiPfT2PCf(&closest, params->paths[i], &self->pos,
                    &segment, &segmentPos, (const VEC3 *)&self->forward, &bestDistanceSq)) {
                const Curve *path = params->paths[i];
                float along;

                Subtract(&offset, &closest, &self->pos);
                along = 0.0f;
                if (self->lean == 2) {
                    along = -Dot(&offset, (const VEC3 *)&self->side);
                } else if (self->lean == 1) {
                    along = Dot(&offset, (const VEC3 *)&self->side);
                }
                if (along > 0.0f && segment != path->count - 1) {
                    Subtract(&direction, (const VEC3 *)&path->points[segment + 1],
                        (const VEC3 *)&path->points[segment]);
                    if (Dot(&direction, (const VEC3 *)&self->forward) <= 0.0f) {
                        continue;
                    }
                    distanceSq = Dot(&offset, &offset);
                    if (distanceSq < bestDistanceSq) {
                        bestDistanceSq = distanceSq;
                        bestSegment = segment;
                        bestSegmentPos = segmentPos;
                        bestPath = i;
                    }
                }
            }
        }
    }
    if (bestPath >= 0) {
        i = bestPath;
        self->segmentPos = bestSegmentPos;
        self->segment = bestSegment;
        self->pathIndex = i;
        self->segmentStart = func_L03_135238(params->paths[i], bestSegment, 0.0f);
        self->pathPos = self->segmentStart + self->segmentPos;
        return 1;
    }
    return 0;
}
