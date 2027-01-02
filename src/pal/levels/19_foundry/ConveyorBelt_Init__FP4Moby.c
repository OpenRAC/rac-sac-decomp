/* ConveyorBelt_Init__FP4Moby -- 436 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Scales the belt's speed to one frame, squares its radius and resolves its curve, then
 * stores the unit direction and the length of every segment of the curve.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/04_metalis/LEVEL_04_167BA0.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct CurvePoint {
    VEC3 pos;                       /* 0x00 */
    float w;                        /* 0x0C */
} CurvePoint;

typedef struct Curve {
    char pad_00[4];
    CurvePoint *points;             /* 0x04 */
    char pad_08[0xC];
    unsigned short count;           /* 0x14 */
} Curve;

typedef struct CurveLink {
    Curve *curve;                   /* 0x00 */
} CurveLink;

typedef struct ConveyorBeltParams {
    CurveLink link;                 /* 0x00 */
    float speed;                    /* 0x04 */
    float radius;                   /* 0x08 */
} ConveyorBeltParams;

typedef struct BeltSegment {
    VEC3 dir;                       /* 0x00 */
    float length;                   /* 0x0C */
} BeltSegment;

typedef struct ConveyorBeltState {
    BeltSegment segments[32];       /* 0x000 */
    unsigned int count;             /* 0x200 */
} ConveyorBeltState;

typedef struct Moby {
    char pad_00[0x54];
    ConveyorBeltParams *params;     /* 0x54 */
    ConveyorBeltState *state;       /* 0x58 */
} Moby;

extern float sqrtf(float x);
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Normalizes a vector in place and returns its former length. */
static __inline__ float Normalize(VEC3 *v)
{
    float squared;
    float length;
    float inverse;

    squared = v->x * v->x + v->y * v->y + v->z * v->z;
    if (squared < 9.5367432e-07f)
        return 0.0f;
    length = sqrtf(squared);
    inverse = 1.0f / length;
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
    return length;
}

int ConveyorBelt_Init__FP4Moby(Moby *self)
{
    ConveyorBeltParams *params;
    ConveyorBeltState *state;
    Curve *curve;
    unsigned int i;

    params = self->params;
    params->speed *= 1.0f / 25.0f;
    params->radius *= params->radius;
    if (!MOBY_InitCurveLink__FP9CurveLink(&params->link))
        return 0;
    curve = params->link.curve;
    state = self->state;
    state->count = curve->count - 1;
    if (state->count > 32)
        return 0;
    for (i = 0; i < state->count; i++) {
        Subtract(&state->segments[i].dir, &curve->points[i + 1].pos, &curve->points[i].pos);
        state->segments[i].length = Normalize(&state->segments[i].dir);
    }
    return 1;
}
