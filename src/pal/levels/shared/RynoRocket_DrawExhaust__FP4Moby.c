/* RynoRocket_DrawExhaust__FP4Moby -- 1132 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Extends the rocket's firecracker trail behind its nozzle and emits a cone of smoke. The right and up axes copied
 * into the nozzle matrix are overwritten when its basis is rebuilt, as in the retail.
 */

/* Smoke particles per frame. */
#define SMOKE_RATE (100.0f * (1.0f / 25.0f))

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

typedef struct MATRIX3 {
    VEC3 right; /* 0x00 */
    VEC3 up; /* 0x0C */
    VEC3 forward; /* 0x18 */
} MATRIX3;

struct FIRECRACKER_SortedTrailActor;
struct SmokeConfig;

typedef struct SmokeConeEmitter {
    const MATRIX4 *matrix; /* 0x00 */
    float angle; /* 0x04 */
    const struct SmokeConfig *config; /* 0x08 */
} SmokeConeEmitter;

typedef struct PAR_SystemIdOrGroup {
    int system; /* 0x00 */
    int isGroup; /* 0x04 */
} PAR_SystemIdOrGroup;

typedef struct RynoRocketState {
    char pad_00[0x2C];
    struct FIRECRACKER_SortedTrailActor *trail; /* 0x2C */
    VEC3 trailPos; /* 0x30 */
} RynoRocketState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x18];
    RynoRocketState *state; /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const struct SmokeConfig D_L03_002D80E0;
extern int D_L03_002960A8;

extern float sqrtf(float x);
extern float floorf(float x);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *up, VEC3 *left, const VEC3 *forward, const VEC3 *cameraForward, const VEC3 *cameraUp);
extern struct FIRECRACKER_SortedTrailActor *FIRECRACKER_Emit__F32FIRECRACKER_SortedTrailBuiltinIDPC4VEC3T1PC7MATRIX3P28FIRECRACKER_SortedTrailActor(int id, const VEC3 *from, const VEC3 *to, const MATRIX3 *matrix, struct FIRECRACKER_SortedTrailActor *trail);
extern void EmitParticles__FP19PAR_SystemIdOrGroupPC16SmokeConeEmitteriff(PAR_SystemIdOrGroup *target, const SmokeConeEmitter *emitter, int count, float start, float length);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(VEC4 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void CopyRow(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC4 *axis, float scale)
{
    out->x = base->x + axis->x * scale;
    out->y = base->y + axis->y * scale;
    out->z = base->z + axis->z * scale;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Completes an upright matrix around its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void FaceCamera(MATRIX3 *out, const VEC3 *forward, const MATRIX4 *camera)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&out->right, &out->up, forward, (const VEC3 *)&camera->forward, (const VEC3 *)&camera->up);
    Copy(&out->forward, forward);
}

static __inline__ void EmitSmoke(int system, const SmokeConeEmitter *emitter, float amount, float minimum, float start, float length)
{
    float count = floorf(amount);

    if (count > minimum) {
        PAR_SystemIdOrGroup target;

        target.system = system;
        target.isGroup = 0;
        EmitParticles__FP19PAR_SystemIdOrGroupPC16SmokeConeEmitteriff(&target, emitter, count, start, length);
    }
}

void RynoRocket_DrawExhaust__FP4Moby(Moby *self)
{
    RynoRocketState *state = self->state;
    MATRIX4 nozzle;
    MATRIX3 facing;
    MATRIX4 cone;
    SmokeConeEmitter emitter;
    const MATRIX4 *camera;

    nozzle.forward.w = self->matrix.forward.w;
    nozzle.right.x = self->matrix.right.x;
    nozzle.right.y = self->matrix.right.y;
    nozzle.right.z = self->matrix.right.z;
    nozzle.right.w = self->matrix.right.w;
    nozzle.up.x = self->matrix.up.x;
    nozzle.up.y = self->matrix.up.y;
    nozzle.up.z = self->matrix.up.z;
    nozzle.up.w = self->matrix.up.w;
    nozzle.pos.x = self->matrix.pos.x;
    nozzle.pos.y = self->matrix.pos.y;
    nozzle.pos.z = self->matrix.pos.z;
    nozzle.pos.w = self->matrix.pos.w;
    nozzle.forward.x = -self->matrix.forward.x;
    nozzle.forward.y = -self->matrix.forward.y;
    nozzle.forward.z = -self->matrix.forward.z;
    BuildBasis(&nozzle, &G_UpVector);
    AddScaled((VEC3 *)&nozzle.pos, (const VEC3 *)&nozzle.pos, &nozzle.forward, 0.6f);

    camera = g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
    FaceCamera(&facing, (const VEC3 *)&self->matrix.forward, camera);
    state->trail = FIRECRACKER_Emit__F32FIRECRACKER_SortedTrailBuiltinIDPC4VEC3T1PC7MATRIX3P28FIRECRACKER_SortedTrailActor(
        1, state->trail ? &state->trailPos : (const VEC3 *)&self->matrix.pos, (const VEC3 *)&self->matrix.pos, &facing, state->trail);
    Copy(&state->trailPos, (const VEC3 *)&self->matrix.pos);
    AddScaled(&state->trailPos, &state->trailPos, &self->matrix.forward, 0.6f);

    CopyRow(&cone.forward, &self->matrix.up);
    CopyRow(&cone.right, &self->matrix.right);
    Negate(&cone.up, &self->matrix.forward);
    cone.up.w = 0.0f;
    AddScaled((VEC3 *)&cone.pos, (const VEC3 *)&self->matrix.pos, &nozzle.forward, 0.6f);
    cone.pos.w = 1.0f;
    emitter.matrix = &cone;
    emitter.config = &D_L03_002D80E0;
    emitter.angle = 0.392699093f;
    EmitSmoke(D_L03_002960A8, &emitter, 3.0f + SMOKE_RATE, 0.0f, -2.0f / SMOKE_RATE, 1.0f / SMOKE_RATE);
}
