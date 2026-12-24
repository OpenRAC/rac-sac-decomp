/* Lvl01Timing02_UpdateLaserField__FP4Moby -- 804 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sweeps the end of every beam from its last position to its target with an eased
 * motion, picks new random targets once they are reached, and queues the drawing.
 *
 * The retail code itself computes and stores middle, the midpoint of each beam,
 * on every pass without ever reading it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

/* One beam of the field. */
typedef struct SecurityLaserBeam {
    char pad_00[0x5C];
    unsigned char active;           /* 0x5C */
    char pad_5D[0x5F];
    unsigned char startBurstActive; /* 0xBC */
    char pad_BD[3];
    VEC3 start;                     /* 0xC0 */
    VEC3 end;                       /* 0xCC */
    char pad_D8[0x18];
    unsigned char endBurstActive;   /* 0xF0 */
    char pad_F1[0x23];
} SecurityLaserBeam;

/* A position on the floor. */
typedef struct FloorPoint {
    float x, z;
} FloorPoint;

typedef struct LaserFieldState {
    SecurityLaserBeam lasers[8];    /* 0x000 */
    FloorPoint targets[8];          /* 0x8A0 */
    FloorPoint origins[8];          /* 0x8E0 */
    float successTime;              /* 0x920 */
} LaserFieldState;

typedef struct CurveData {
    int count;                      /* 0x00 */
    VEC4 *points;                   /* 0x04 */
} CurveData;

typedef struct LaserFieldLinks {
    struct Moby *controller;        /* 0x00 */
    struct Moby *buttons;           /* 0x04 */
    CurveData *startCurve;          /* 0x08 */
    CurveData *endCurve;            /* 0x0C */
} LaserFieldLinks;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    LaserFieldLinks *links;         /* 0x54 */
    LaserFieldState *state;         /* 0x58 */
    char pad_5C[0x14];
    float moveTime;                 /* 0x70 */
} Moby;

extern int rand(void);
extern void Lvl01Timing02_RenderCallback__FPC18DRAW_RenderContextPv(const void *context, void *data);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(void (*callback)(const void *context, void *data), void *data, unsigned int order);

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

/* Eased interpolation between two values. */
static __inline__ float SmoothLerp(const float *from, const float *to, float t)
{
    float t2;

    if (t <= 0.0001f) {
        return *from;
    }
    if (t >= 0.999f) {
        return *to;
    }
    t2 = t * t;
    return (*to - *from) * (-2.0f * t2 * t + 3.0f * t2) + *from;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void PickTarget(const VEC4 *point, FloorPoint *target, FloorPoint *origin, const VEC3 *end)
{
    float x = point->x + RandomFloat(-0.3f, 0.3f);
    float z = point->z + RandomFloat(-2.0f, 2.0f);

    target->x = x;
    target->z = z;
    origin->x = end->x;
    origin->z = end->z;
}

void Lvl01Timing02_UpdateLaserField__FP4Moby(Moby *self)
{
    LaserFieldLinks *links = self->links;
    LaserFieldState *state = self->state;
    int arrived = 0;
    VEC4 *endPoints;
    unsigned int i;

    self->moveTime += 0.1f;
    if (self->moveTime >= 1.0f) {
        self->moveTime = 1.0f;
        arrived = 1;
    }
    endPoints = links->endCurve->points;
    for (i = 0; i < 8; i++) {
        SecurityLaserBeam *laser = &state->lasers[i];
        VEC3 *start = &laser->start;
        VEC3 *end = &laser->end;
        VEC3 along, middle;

        end->x = SmoothLerp(&state->origins[i].x, &state->targets[i].x, self->moveTime);
        end->z = SmoothLerp(&state->origins[i].z, &state->targets[i].z, self->moveTime);
        Subtract(&along, end, start);
        AddScaled(&middle, start, &along, 0.5f);
        if (arrived) {
            PickTarget(&endPoints[i], &state->targets[i], &state->origins[i], end);
        }
    }
    DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(Lvl01Timing02_RenderCallback__FPC18DRAW_RenderContextPv, self, 0);
    if (arrived) {
        self->moveTime = 0.0f;
    }
}
