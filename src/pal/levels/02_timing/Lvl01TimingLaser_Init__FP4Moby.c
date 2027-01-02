/* Lvl01TimingLaser_Init__FP4Moby -- 196 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Resolves the path of the laser, converts its speeds to units and radians per
 * frame and puts the beam at the start of the path.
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

extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern void SecurityLaserBeam_Init__Fv(void);
extern void Lvl01TimingLaser_Reset__FP4Moby(Moby *self);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float DegreesToRadians(float degrees)
{
    return degrees * 3.14159274f / 180.0f;
}

int Lvl01TimingLaser_Init__FP4Moby(Moby *self)
{
    TimingLaserParams *params = self->params;
    TimingLaserState *state = self->state;

    MOBY_InitCurveLink__FP9CurveLink(&params->path);
    CopyVector(&state->start, &self->pos);
    state->resetCount = 0;
    params->speed *= 1.0f / 25.0f;
    params->turnSpeed = DegreesToRadians(params->turnSpeed) * (1.0f / 25.0f);
    Lvl01TimingLaser_Reset__FP4Moby(self);
    self->phase = 3;
    SecurityLaserBeam_Init__Fv();
    return 1;
}
