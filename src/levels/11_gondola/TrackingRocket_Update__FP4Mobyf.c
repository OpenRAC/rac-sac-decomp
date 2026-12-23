/* TrackingRocket_Update__FP4Mobyf -- 1288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Flies a tracking rocket for one frame: turns it towards its target, marks the
 * target with a reticle, blows the rocket up when it hits something or its time
 * is over, and leaves a trail of dust and smoke.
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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MATRIX43 {
    VEC3 right;                     /* 0x00 */
    VEC3 up;                        /* 0x0C */
    VEC3 forward;                   /* 0x18 */
    VEC3 pos;                       /* 0x24 */
} MATRIX43;

typedef struct SpringParams {
    float unk_00[3];                /* 0x00 */
} SpringParams;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    int pad_0C;
    void *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
} CollSurfaceInfo;

typedef struct Reticle {
    char pad_00[0x28];
} Reticle;

typedef struct DustParams DustParams;
typedef struct SmokeConfig SmokeConfig;

typedef struct DUST_ConeEmitter {
    MATRIX43 matrix;                /* 0x00 */
    float angle;                    /* 0x30 */
    float unk_34;                   /* 0x34 */
    float unk_38;                   /* 0x38 */
    const DustParams *params;       /* 0x3C */
    VEC3 velocity;                  /* 0x40 */
    struct Moby *parent;            /* 0x4C */
} DUST_ConeEmitter;

typedef struct SmokeMovingConeEmitter {
    const MATRIX4 *matrix;          /* 0x00 */
    float angle;                    /* 0x04 */
    const SmokeConfig *config;      /* 0x08 */
    VEC3 velocity;                  /* 0x0C */
    VEC3 unk_18;                    /* 0x18 */
} SmokeMovingConeEmitter;

/* Particles go either to a numbered system or to a private group. */
typedef struct PAR_SystemIdOrGroup {
    int system;                     /* 0x00 */
    int isGroup;                    /* 0x04 */
} PAR_SystemIdOrGroup;

typedef struct TrackingRocketParams {
    float damage;                   /* 0x00 */
    float unk_04;                   /* 0x04 */
    float duration;                 /* 0x08 */
    float unk_0C;                   /* 0x0C */
    float speed;                    /* 0x10 */
    SpringParams turnSpring;        /* 0x14 */
    float dustRate;                 /* 0x20 */
    float dustAngle;                /* 0x24 */
    const DustParams *dust;         /* 0x28 */
    float smokeRate;                /* 0x2C */
    float smokeAngle;               /* 0x30 */
    const SmokeConfig *smoke;       /* 0x34 */
    float trailOffset;              /* 0x38 */
} TrackingRocketParams;

typedef struct TrackingRocketState {
    const TrackingRocketParams *params; /* 0x00 */
    struct Moby *target;            /* 0x04 */
    VEC3 targetOffset;              /* 0x08 */
    VEC3 turnSpeed;                 /* 0x14 */
    float dustCount;                /* 0x20 */
    float smokeCount;               /* 0x24 */
    Reticle reticle;                /* 0x28 */
} TrackingRocketState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    TrackingRocketState *state;     /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

extern const VEC3 G_UpVector;
extern float g_reticle_defaultNormalOffset;
extern int D_L11_00285A50;
extern int D_L11_00285A54;

extern float sqrtf(float x);
extern float floorf(float x);
extern void TrackingRocket_Detnonate__FP4Moby(Moby *self);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void GU_Rotate__FP7MATRIX4P4VEC3RC4VEC4RC12SpringParamsT2(MATRIX4 *matrix, VEC3 *speed, const VEC4 *forward, const SpringParams *spring, const VEC4 *up);
extern void Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(Reticle *reticle, const VEC3 *pos, const VEC3 *normal, float offset, unsigned int color);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int arg9);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int id, const DUST_ConeEmitter *emitter, int count, float start, float step);
extern void EmitParticles__FP19PAR_SystemIdOrGroupPC22SmokeMovingConeEmitteriff(PAR_SystemIdOrGroup *target, const SmokeMovingConeEmitter *emitter, int count, float start, float step);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Set4(VEC4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static __inline__ void Zero(VEC3 *v)
{
    v->z = v->y = v->x = 0.0f;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    Set4(out, in->x, in->y, in->z, in->w);
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    Set(out, -in->x, -in->y, -in->z);
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    Set(out, s * v->x, s * v->y, s * v->z);
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    Set(out, a->x + b->x * s, a->y + b->y * s, a->z + b->z * s);
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *v, const VEC3 *other)
{
    v->x += other->x;
    v->y += other->y;
    v->z += other->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.53674316e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Turns the rocket towards its target and marks the target. */
static __inline__ void FollowTarget(Moby *self, TrackingRocketState *state, const TrackingRocketParams *params)
{
    if (state->target) {
        VEC3 targetPos;
        VEC4 forward;

        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&targetPos, &state->target->matrix, &state->targetOffset);
        Subtract((VEC3 *)&forward, &targetPos, (VEC3 *)&self->matrix.pos);
        Normalize((VEC3 *)&forward);
        forward.w = 1.0f;
        GU_Rotate__FP7MATRIX4P4VEC3RC4VEC4RC12SpringParamsT2(
            &self->matrix, &state->turnSpeed, &forward, &params->turnSpring, (const VEC4 *)&G_UpVector);
        Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(
            &state->reticle, &targetPos, &G_UpVector, g_reticle_defaultNormalOffset, 0);
    }
}

/* Emits the whole particles due this frame and keeps the fraction. */
static __inline__ void EmitDust(int id, const DUST_ConeEmitter *emitter, float *count, float rate)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float old = *count;
    float total = old + rate;
    float whole = floorf(total);

    if (whole > 0.0f) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(id, emitter, (int)whole, (1.0f - old) * step, step);
        *count = total - whole;
    } else {
        *count = total;
    }
}

static __inline__ void EmitSmoke(int id, const SmokeMovingConeEmitter *emitter, float *count, float rate)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float old = *count;
    float total = old + rate;
    float whole = floorf(total);

    if (whole > 0.0f) {
        PAR_SystemIdOrGroup target;

        target.system = id;
        target.isGroup = 0;
        EmitParticles__FP19PAR_SystemIdOrGroupPC22SmokeMovingConeEmitteriff(
            &target, emitter, (int)whole, (1.0f - old) * step, step);
        *count = total - whole;
    } else {
        *count = total;
    }
}

void TrackingRocket_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    TrackingRocketState *state;
    const TrackingRocketParams *params;

    self->timer -= 1.0f;
    if (self->timer <= 0.0f) {
        TrackingRocket_Detnonate__FP4Moby(self);
        return;
    }
    state = self->state;
    params = state->params;
    FollowTarget(self, state, params);
    {
        CollSurfaceInfo info;
        float distance;
        VEC3 velocity;
        DUST_ConeEmitter dust;
        MATRIX4 matrix;
        SmokeMovingConeEmitter smoke;

        if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
                &distance, &info, (VEC3 *)&self->matrix.pos, (VEC3 *)&self->matrix.forward, params->speed,
                0x28, 0, 0, 0)) {
            TrackingRocket_Detnonate__FP4Moby(self);
            return;
        }
        Scale(&velocity, (VEC3 *)&self->matrix.forward, params->speed);
        Copy(&dust.velocity, &velocity);
        dust.angle = params->dustAngle;
        AddScaled(&dust.matrix.pos, (VEC3 *)&self->matrix.pos, (VEC3 *)&self->matrix.forward, params->trailOffset);
        Negate(&dust.matrix.forward, (VEC3 *)&self->matrix.forward);
        Copy(&dust.matrix.right, (VEC3 *)&self->matrix.right);
        Copy(&dust.matrix.up, (VEC3 *)&self->matrix.up);
        dust.unk_34 = 0.0f;
        dust.unk_38 = 0.0f;
        dust.params = params->dust;
        dust.parent = 0;
        EmitDust(D_L11_00285A50, &dust, &state->dustCount, params->dustRate);

        Copy4(&matrix.forward, &self->matrix.up);
        Copy4(&matrix.right, &self->matrix.right);
        Negate((VEC3 *)&matrix.up, (VEC3 *)&self->matrix.forward);
        Copy((VEC3 *)&matrix.pos, &dust.matrix.pos);
        matrix.up.w = 0.0f;
        matrix.pos.w = 1.0f;
        smoke.matrix = &matrix;
        smoke.config = params->smoke;
        smoke.angle = params->smokeAngle;
        Copy(&smoke.velocity, &velocity);
        Zero(&smoke.unk_18);
        EmitSmoke(D_L11_00285A54, &smoke, &state->smokeCount, params->smokeRate);

        Add((VEC3 *)&self->matrix.pos, &velocity);
    }
}
