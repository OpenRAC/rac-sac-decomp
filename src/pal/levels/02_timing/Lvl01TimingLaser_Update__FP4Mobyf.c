/* Lvl01TimingLaser_Update__FP4Mobyf -- 1072 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts and stops the beam as the lasers are switched, and while the camera is
 * near lets its end follow the path, turning no faster than its turn speed.
 * The clamped cosine is stored back into its variable and that store is never read;
 * the retail makes it all the same.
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

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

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

typedef struct LaserAcceleration {
    float acceleration; /* 0x00 */
    float deceleration; /* 0x04 */
    float maxSpeed; /* 0x08 */
} LaserAcceleration;

struct DRAW_RenderContext;
struct DustyLaserConfig;
struct SecurityLaserBeamConfig;
struct SecurityLaserEndBurstConfig;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern unsigned char D_L02_0021212C;
extern unsigned char D_L02_0021212D;
extern unsigned char D_L02_0021212E;
extern const LaserAcceleration D_L02_00249E38;
extern const struct DustyLaserConfig D_L02_00249E48;
extern const struct SecurityLaserBeamConfig G_securityLaserBeamDefaultConfig;
extern const struct SecurityLaserEndBurstConfig G_securityLaserBeamDefaultBurstConfig;
extern float sqrtf(float x);
extern float acosf(float x);
extern float cosf(float x);
extern void SecurityLaserBeam_Start__FP17SecurityLaserBeamPC16DustyLaserConfigPC23SecurityLaserBeamConfigPC27SecurityLaserEndBurstConfig(void *beam, const struct DustyLaserConfig *laser, const struct SecurityLaserBeamConfig *config, const struct SecurityLaserEndBurstConfig *burst);
extern void SecurityLaserBeam_Stop__FP17SecurityLaserBeam(void *beam);
extern void Lvl01TimingLaser_RenderCallback__FPC18DRAW_RenderContextPv(const struct DRAW_RenderContext *context, void *data);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(void (*callback)(const struct DRAW_RenderContext *, void *), void *data, unsigned int flags);
extern void Lvl01TimingLaser_Reset__FP4Moby(Moby *self);
extern int GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(VEC3 *pos, const Curve *curve, unsigned char *segment, float distance, int loop, VEC3 *direction, float *left, int a7);
extern int GU_IsPointToLeft__H2Z4VEC4Z4VEC2_PCX01PCX11_b(const VEC3 *forward, const VEC2 *point);
extern void GU_AccelDescelFrameCorrect__FPffT0fff(float *value, float target, float *speed, float acceleration, float deceleration, float maxSpeed);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ const CurvePoint *PointAt(const Curve *curve, int i)
{
    return &curve->points[i];
}

static __inline__ float DistanceSquared(const VEC3 *from, const VEC4 *to)
{
    float x = to->x - from->x;
    float y = to->y - from->y;
    float z = to->z - from->z;

    return x * x + y * y + z * z;
}

static __inline__ void SubtractGround(VEC2 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

static __inline__ float DotGround(const VEC2 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->z;
}

static __inline__ void SetLength2(VEC2 *v, float length)
{
    float scale = v->x * v->x + v->y * v->y;

    if (!(scale < 9.53674316e-07f)) {
        scale = length / sqrtf(scale);
        v->x = scale * v->x;
        v->y = scale * v->y;
    }
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    if (*value < *low)
        return low;
    if (*high < *value)
        return high;
    return value;
}

static __inline__ float ClampCosine(float value)
{
    float low = -1.0f;
    float high = 1.0f;

    value = *Clamp(&value, &low, &high);
    return value;
}

static __inline__ float LimitAngle(float angle, float limit)
{
    if (__builtin_fabsf(angle) >= limit)
        return limit;
    return angle;
}

static __inline__ void RotateGround(VEC3 *v, float cosine, float sine)
{
    float x = v->x;
    float z = v->z;

    v->x = x * cosine - z * sine;
    v->z = z * cosine + x * sine;
}

static __inline__ void AddScaledGround(VEC3 *v, const VEC3 *direction, float scale)
{
    v->x += direction->x * scale;
    v->z += direction->z * scale;
}

void Lvl01TimingLaser_Update__FP4Mobyf(Moby *self, float dt)
{
    TimingLaserParams *params = self->params;
    TimingLaserState *state = self->state;
    const MATRIX4 *camera = GetCameraMatrix();
    VEC2 direction;
    float angle;
    float cosine;
    float sine;
    VEC3 *forward;
    float *speed;
    float targetSpeed;

    if (camera == 0)
        return;
    if (self->phase == 0) {
        SecurityLaserBeam_Start__FP17SecurityLaserBeamPC16DustyLaserConfigPC23SecurityLaserBeamConfigPC27SecurityLaserEndBurstConfig(state->beam, &D_L02_00249E48, &G_securityLaserBeamDefaultConfig, &G_securityLaserBeamDefaultBurstConfig);
        self->phase = 1;
    } else if (self->phase == 1) {
        if (!D_L02_0021212E)
            self->phase = 2;
        DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(Lvl01TimingLaser_RenderCallback__FPC18DRAW_RenderContextPv, state, 0);
    } else if (self->phase == 2) {
        SecurityLaserBeam_Stop__FP17SecurityLaserBeam(state->beam);
        self->phase = 3;
    } else if (self->phase == 3) {
        if (D_L02_0021212E)
            self->phase = 0;
        return;
    }
    if (D_L02_0021212D)
        return;
    if (D_L02_0021212C != state->resetCount) {
        Lvl01TimingLaser_Reset__FP4Moby(self);
        state->resetCount = D_L02_0021212C;
    }
    if (DistanceSquared(&state->end, &camera->pos) >= 75.0f * 75.0f)
        return;
    forward = &self->forward;
    GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(&state->target, params->path.curve, &state->segment, state->speed * 1.25f, 1, 0, 0, 1);
    SubtractGround(&direction, &state->target, &state->end);
    SetLength2(&direction, 1.0f);
    angle = LimitAngle(acosf(ClampCosine(DotGround(&direction, forward))), params->turnSpeed);
    if (GU_IsPointToLeft__H2Z4VEC4Z4VEC2_PCX01PCX11_b(forward, &direction))
        angle = -angle;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    RotateGround(forward, cosine, sine);
    AddScaledGround(&state->end, forward, state->speed);
    speed = PointAt(params->path.curve, state->segment)->speed;
    if (speed != 0)
        targetSpeed = *speed * (1.0f / 25.0f);
    else
        targetSpeed = params->speed;
    GU_AccelDescelFrameCorrect__FPffT0fff(&state->speed, targetSpeed, &state->acceleration, D_L02_00249E38.acceleration, D_L02_00249E38.deceleration, D_L02_00249E38.maxSpeed);
}
