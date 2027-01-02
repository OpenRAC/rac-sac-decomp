/* VehicleMissile_Update__FP4Mobyf -- 1688 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies the vehicle's missile one frame: drops a dead target or looks for a new one, turns towards it,
 * detonates on whatever its path hits, leaves dust and smoke behind, moves, spins and counts its time
 * down.
 *
 * The step of the turn follows the 50 frames per second of this release; its decay is still the one
 * for 60.
 *
 * Seek returns whether the turn has come to rest and its only caller does not use that, so the compiler
 * removes the comparison. The retail code shows that two floats were compared there, because a register is
 * copied after the first call and not at the end of the block, but not which ones: the angle to the target
 * matches as well.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { VEC3 xyz; float w; } VEC4;
typedef struct MATRIX3 { VEC3 row[3]; } MATRIX3;
typedef struct MATRIX4 { VEC4 left, up, at, pos; } MATRIX4;
struct ParticleLook;

typedef struct DUST_ConeEmitter {
    MATRIX3 axes;               /* 0x00 */
    VEC3 pos;                   /* 0x24 */
    float cosAngle;             /* 0x30 */
    float unk_34;               /* 0x34 */
    float unk_38;               /* 0x38 */
    const struct ParticleLook *look;    /* 0x3C */
    VEC3 velocity;              /* 0x40 */
    float unk_4C;               /* 0x4C */
} DUST_ConeEmitter;

typedef struct SmokeMovingConeEmitter {
    const MATRIX4 *matrix;      /* 0x00 */
    float angle;                /* 0x04 */
    const struct ParticleLook *look;    /* 0x08 */
    VEC3 velocity;              /* 0x0C */
    VEC3 unk_18;                /* 0x18 */
} SmokeMovingConeEmitter;

typedef struct PAR_SystemIdOrGroup {
    int system;                 /* 0x00 */
    void *group;                /* 0x04 */
} PAR_SystemIdOrGroup;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct HoverVars {
    char pad_00[0x74];
    unsigned int flags;         /* 0x74 */
} HoverVars;

typedef struct MissileState {
    Moby *target;               /* 0x00 */
    Moby *owner;                /* 0x04 */
    float turnSpeed;            /* 0x08 */
    float dustCount;            /* 0x0C */
    float smokeCount;           /* 0x10 */
} MissileState;

struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    char pad_46[0x12];
    void *state;                /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[8];
    float timer;                /* 0x70 */
};

typedef struct CollSurfaceInfo {
    VEC3 normal;                /* 0x00 */
    int pad_0C;                 /* 0x0C */
    Moby *moby;                 /* 0x10 */
    int type;                   /* 0x14 */
    int pad_18[2];              /* 0x18 */
} CollSurfaceInfo;

extern int D_L26_00204078;
extern int D_L26_0020407C;
extern const struct ParticleLook D_L26_00237E78;
extern const struct ParticleLook D_L26_00237EB0;
extern float floorf(float x);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int system, const DUST_ConeEmitter *emitter, int count, float first, float step);
extern void EmitParticles__FP19PAR_SystemIdOrGroupPC22SmokeMovingConeEmitteriff(PAR_SystemIdOrGroup *target, const SmokeMovingConeEmitter *emitter, int count, float first, float step);
struct AutoAimConfig;
extern const struct AutoAimConfig D_L26_00204080;
extern float sqrtf(float x);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *matrix, float x, float y, float z);
extern void VehicleMissile_Detonate__FP4Moby(Moby *self);
extern int ClankVehicleHover_AutoAim__FPP4MobyiPC7MATRIX4PC30ClankVehicleHoverAutoAimConfig(Moby **targets, int count, const MATRIX4 *matrix, const struct AutoAimConfig *config);
extern VEC3 *VehicleObstacle_GetTargetPos__FP4Moby(Moby *moby);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(VEC3 *current, float *speed, const VEC3 *target, float dt, float damping);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *right, VEC3 *up, const VEC3 *forward, const VEC3 *upHint, const VEC3 *rightHint);
extern int VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(VEC3 *out, const VEC3 *pos, int *section, Moby **support);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int sections);
extern void VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(MATRIX4 *m, float x, float y, float z, float angle);

static __inline__ void Set3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Scale3(VEC3 *out, const VEC3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *v)
{
    out->xyz.x = v->xyz.x;
    out->xyz.y = v->xyz.y;
    out->xyz.z = v->xyz.z;
    out->w = v->w;
}

static __inline__ void Negate3(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void AddScaled3(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void EmitDust(int system, const DUST_ConeEmitter *emitter, float rate, float *count)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float start = *count;
    float total = start + rate;
    float whole = floorf(total);

    if (whole > 0.0f) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(system, emitter, (int)whole, (1.0f - start) * step, step);
        *count = total - whole;
    } else {
        *count = total;
    }
}

static __inline__ void EmitSmoke(int system, const SmokeMovingConeEmitter *emitter, float rate, float *count)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float start = *count;
    float total = start + rate;
    float whole = floorf(total);

    if (whole > 0.0f) {
        PAR_SystemIdOrGroup target;

        target.system = system;
        target.group = 0;
        EmitParticles__FP19PAR_SystemIdOrGroupPC22SmokeMovingConeEmitteriff(&target, emitter, (int)whole, (1.0f - start) * step, step);
        *count = total - whole;
    } else {
        *count = total;
    }
}

static __inline__ void Sub3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void NormalizeSafe(VEC3 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(length < 9.53674316e-07f)) {
        float scale = 1.0f / sqrtf(length);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void ScaleMatrix(MATRIX4 *matrix, float scale)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, matrix, scale, scale, scale);
}

static __inline__ void Spin(MATRIX4 *m, const VEC3 *axis, float angle)
{
    VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(m, axis->x, axis->y, axis->z, angle);
}

/* Turns the missile towards its target. Returns whether the turn has come to rest;
 * the only caller does not use the result. */
static __inline__ int Seek(Moby *moby, MissileState *state)
{
    VEC3 target;
    VEC3 toTarget;

    if (state->target->type->id == 0xC469A500) {
        Copy3(&target, VehicleObstacle_GetTargetPos__FP4Moby(state->target));
    } else {
        MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(state->target, &target, 0, 0);
    }
    Sub3(&toTarget, &target, &moby->matrix.pos.xyz);
    NormalizeSafe(&toTarget);
    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(&moby->matrix.at.xyz, &state->turnSpeed, &toTarget, 60.0f * (1.0f / 50.0f), 0.36787945f);
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&moby->matrix.left.xyz, &moby->matrix.up.xyz, &moby->matrix.at.xyz, &moby->matrix.up.xyz, &moby->matrix.left.xyz);
    return state->turnSpeed == 0.0f;
}

typedef struct Bool { unsigned char value; } Bool;

/* Whether a ray hit something other than the owner of the missile. */
static __inline__ Bool HitsOther(const CollSurfaceInfo *info, const MissileState *state)
{
    int isMoby = info->type == 2;
    Bool hit;

    hit.value = 0;
    if (!isMoby || info->moby != state->owner) {
        hit.value = 1;
    }
    return hit;
}

void VehicleMissile_Update__FP4Mobyf(Moby *moby, float dt)
{
    MissileState *state;

    ScaleMatrix(&moby->matrix, 1.3333334f);
    state = moby->state;
    if (((HoverVars *)state->owner->state)->flags & 0x40) {
        VehicleMissile_Detonate__FP4Moby(moby);
    }
    if (state->target != 0 && (state->target->flags & 7) != 1) {
        state->target = 0;
    }
    if (state->target != 0 && state->target->type->id == 0xC469A500 && state->target->mode == 1) {
        state->target = 0;
    }
    if (state->target == 0) {
        ClankVehicleHover_AutoAim__FPP4MobyiPC7MATRIX4PC30ClankVehicleHoverAutoAimConfig(&state->target, 1, &moby->matrix, &D_L26_00204080);
    }
    if (state->target != 0) {
        Seek(moby, state);
    }
    {
    CollSurfaceInfo info;
    VEC3 pos;
    int section;
    float distance;
    DUST_ConeEmitter dust;
    MATRIX4 matrix;
    SmokeMovingConeEmitter smoke;

    VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(&pos, &moby->matrix.pos.xyz, &section, 0);
    /* The missile flies 120 miles per hour, written here in metres per frame. */
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, &pos, &moby->matrix.at.xyz, (120.0f * 0.44704f * (1.0f / 50.0f)), 0x28, 0, 0, 1 << section)) {
        if (HitsOther(&info, state).value) {
            VehicleMissile_Detonate__FP4Moby(moby);
            return;
        }
    }
    Scale3(&dust.velocity, &moby->matrix.at.xyz, (120.0f * 0.44704f * (1.0f / 50.0f)));
    dust.cosAngle = 0.9238795f;
    AddScaled3(&dust.pos, &moby->matrix.pos.xyz, &moby->matrix.at.xyz, -0.5f);
    Negate3(&dust.axes.row[2], &moby->matrix.at.xyz);
    Copy3(&dust.axes.row[0], &moby->matrix.left.xyz);
    Copy3(&dust.axes.row[1], &moby->matrix.up.xyz);
    dust.unk_34 = 0.0f;
    dust.unk_38 = 0.0f;
    dust.look = &D_L26_00237E78;
    dust.unk_4C = 0.0f;
    EmitDust(D_L26_00204078, &dust, (200.0f * (1.0f / 50.0f)), &state->dustCount);

    Copy4(&matrix.at, &moby->matrix.up);
    Copy4(&matrix.left, &moby->matrix.left);
    Negate3(&matrix.up.xyz, &moby->matrix.at.xyz);
    matrix.up.w = 0.0f;
    Copy3(&matrix.pos.xyz, &dust.pos);
    matrix.pos.w = 1.0f;
    smoke.matrix = &matrix;
    smoke.look = &D_L26_00237EB0;
    smoke.angle = 0.3926991f;
    Scale3(&smoke.velocity, &moby->matrix.at.xyz, (120.0f * 0.44704f * (1.0f / 50.0f)));
    Set3(&smoke.unk_18, 0.0f, 0.0f, 0.0f);
    EmitSmoke(D_L26_0020407C, &smoke, (600.0f * (1.0f / 50.0f)), &state->smokeCount);
    AddScaled3(&moby->matrix.pos.xyz, &moby->matrix.pos.xyz, &moby->matrix.at.xyz, (120.0f * 0.44704f * (1.0f / 50.0f)));
    Spin(&moby->matrix, &moby->matrix.at.xyz, 12.0f * (1.0f / 50.0f));
    ScaleMatrix(&moby->matrix, 0.75f);
    moby->timer -= 1.0f;
    if (moby->timer <= 0.0f) {
        VehicleMissile_Detonate__FP4Moby(moby);
    }
    }
}
