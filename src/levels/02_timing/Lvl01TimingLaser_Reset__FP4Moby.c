/* Lvl01TimingLaser_Reset__FP4Moby -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the laser back at the first point of its path, facing the second one.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

struct Moby;

typedef struct CurvePoint {
    VEC3 pos; /* 0x00 */
    float *speed; /* 0x0C */
} CurvePoint;

typedef struct Curve {
    int unk_00;
    CurvePoint *points; /* 0x04 */
} Curve;

typedef struct CurveLink {
    Curve *curve;
} CurveLink;

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct TimingLaserParams {
    int unk_00; /* 0x00 */
    CurveLink path; /* 0x04 */
    float speed; /* 0x08 */
    float turnSpeed; /* 0x0C */
} TimingLaserParams;

typedef struct TimingLaserState {
    char beam[0xC0]; /* 0x000 */
    VEC3 start; /* 0x0C0 */
    VEC3 end; /* 0x0CC */
    char pad_0D8[0x3C];
    VEC3 target; /* 0x114 */
    VEC2 unk_120; /* 0x120 */
    float speed; /* 0x128 */
    float acceleration; /* 0x12C */
    unsigned char segment; /* 0x130 */
    unsigned char resetCount; /* 0x131 */
} TimingLaserState;

typedef struct Moby {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC3 forward; /* 0x20 */
    float forwardW;
    VEC3 pos; /* 0x30 */
    float posW;
    char pad_40[0x6];
    unsigned char phase; /* 0x46 */
    char pad_47[0xD];
    TimingLaserParams *params; /* 0x54 */
    TimingLaserState *state; /* 0x58 */
} Moby;

extern const VEC3 g_zeroVec3;
extern float sqrtf(float x);

static __inline__ void SetGround(VEC2 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->z;
}

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.53674316e-07f)) {
        float length = sqrtf(square);
        float scale;

        scale = 1.0f / length;
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

void Lvl01TimingLaser_Reset__FP4Moby(Moby *self)
{
    TimingLaserState *state = self->state;
    TimingLaserParams *params = self->params;

    SetGround(&state->unk_120, &g_zeroVec3);
    state->speed = params->speed;
    state->acceleration = 0.0f;
    state->segment = 0;
    CopyVector(&state->end, &params->path.curve->points[0].pos);
    Subtract(&self->forward, &params->path.curve->points[1].pos, &params->path.curve->points[0].pos);
    Normalize(&self->forward);
    Add(&state->target, &state->end, &self->forward);
}
