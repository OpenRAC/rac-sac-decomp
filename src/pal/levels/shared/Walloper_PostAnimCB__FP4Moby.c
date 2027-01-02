/* Walloper_PostAnimCB__FP4Moby -- 4284 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the glove after the animation of its player: moves the shock sphere with the
 * hand, grows and shrinks it with the punches, leaves dust and sparks behind a dash,
 * starts the shock wave of the ground slam, draws the sphere with its wisps and
 * deflects the projectiles inside it.
 *
 * As in the retail code, the loop for the wisp of the idle glove runs only once, the number of
 * projectiles is tested twice, the place of the dust is also stored on the stack, where nothing
 * reads it, and the height part of the direction of a projectile is stored and then overwritten
 * with zero.
 *
 * Erased operation: EmitBetween tests whether its two places differ and nothing reads
 * the answer. The compiler removes the test; its trace is the order of the stack slots
 * that hold the shared addresses, which follows from the size of the function before
 * its optimization.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct UV {
    float u, v;
} UV;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int bank;
    unsigned int id;
} SOUND_ASSET_HANDLE;

struct Moby;
struct PLAYER;

typedef struct ProjectileVTable {
    char pad_00[8];
    short deflectDelta;                 /* 0x08 */
    short pad_0A;
    void (*deflect)(void *self, struct Moby *moby, const VEC3 *direction, int a, int b); /* 0x0C */
} ProjectileVTable;

typedef struct Projectile {
    int field_00;
    const ProjectileVTable *vtable;     /* 0x04 */
} Projectile;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;                 /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    const MobyClass *info;              /* 0x10 */
} MobyType;

typedef struct AnimData {
    char pad_00[0x10];
    float speed;                        /* 0x10 */
} AnimData;

typedef struct WalloperState {
    struct PLAYER *player;              /* 0x00 */
    char pad_04[0x18];
    float width;                        /* 0x1C */
    float height;                       /* 0x20 */
    float delay;                        /* 0x24 */
    UV scroll;                          /* 0x28 */
    unsigned char slammed;              /* 0x30 */
    VEC3 center;                        /* 0x34 */
    VEC3 lastPos;                       /* 0x40 */
    char pad_4C[0x40];
    int unk_8C;                         /* 0x8C */
    char pad_90[0x40];
    int unk_D0;                         /* 0xD0 */
    char wisps[0x14];                   /* 0xD4 */
    int boltCount;                      /* 0xE8 */
    unsigned int bolts[3];              /* 0xEC */
    float dustCount;                    /* 0xF8 */
    float sparkCount;                   /* 0xFC */
    float idleWidth;                    /* 0x100 */
} WalloperState;

typedef struct Moby {
    VEC4 row[3];                        /* 0x00 */
    VEC4 pos;                           /* 0x30 */
    const MobyType *type;               /* 0x40 */
    char pad_44;
    unsigned char mode;                 /* 0x45 */
    char pad_46[2];
    AnimData *anim;                     /* 0x48 */
    char pad_4C[0xC];
    void *state;                        /* 0x58 */
    char pad_5C[0x14];
    float timer;                        /* 0x70 */
} Moby;

typedef struct EasedValue {
    float value;                        /* 0x00 */
    float target;                       /* 0x04 */
    float speed;                        /* 0x08 */
    float acceleration;                 /* 0x0C */
    float deceleration;                 /* 0x10 */
    float maxSpeed;                     /* 0x14 */
} EasedValue;

typedef struct PLAYER {
    char pad_000[0x134];
    EasedValue forwardGain;             /* 0x134 */
    char pad_14C[0x114];
    Moby *moby;                         /* 0x260 */
    char pad_264[0x150];
    Moby *weapon;                       /* 0x3B4 */
    char pad_3B8[0x6FC];
    short state;                        /* 0xAB4 */
    short nextState;                    /* 0xAB6 */
} PLAYER;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level;                 /* 0x5C */
    int slams;                          /* 0x60 */
} GadgetData;

typedef struct WispConfig {
    char pad_00[0x14];
    float frameCount;                   /* 0x14 */
    char pad_18[0x18];
    float frameWidth;                   /* 0x30 */
} WispConfig;

typedef struct Wisp {
    float life;                         /* 0x00 */
    VEC3 direction;                     /* 0x04 */
    float uStart;                       /* 0x10 */
    float uEnd;                         /* 0x14 */
    const float *length;                /* 0x18 */
    const VEC3 *origin;                 /* 0x1C */
    const WispConfig *config;           /* 0x20 */
} Wisp;

typedef struct DUST_SphereEmitter {
    VEC3 center;                        /* 0x00 */
    float radius0, radius1;             /* 0x0C */
    float height0, height1;             /* 0x14 */
    const void *config;                 /* 0x1C */
} DUST_SphereEmitter;

typedef struct ShockwaveTroupe ShockwaveTroupe;
typedef struct ShockwaveParams ShockwaveParams;
typedef void (*ShockwaveHitFn)(Moby *moby, const VEC3 *pos, float radius);
extern const VEC3 D_L03_002D8528;
extern const float D_L03_002D8538[];
extern const WispConfig D_L03_002966C0;
extern const WispConfig D_L03_002966F8;
extern int D_L03_00296750;
extern DUST_SphereEmitter D_L03_00296758[];
extern int D_L03_00296798;
extern DUST_SphereEmitter D_L03_002967A0[];
extern const SOUND_ASSET_HANDLE D_L03_003DAD00;
extern ShockwaveTroupe D_L03_003DDBE8;
extern const ShockwaveParams D_L03_002D8580;
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern float floorf(float x);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int GADGET_IsTransformed__FUi(unsigned int gadget);
extern int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int flag, int t);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern Wisp *PAR_Emit__FPiP9PAR_Groupi(int *count, void *group, int wanted);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_SetMeshGroupVisibility__FP4MobyUcb(Moby *moby, unsigned int group, int visible);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float distance, unsigned char channel, int loop);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system, const DUST_SphereEmitter *emitter, int wanted, float age, float step);
extern void GU_AccelDescelFrameCorrect__FPffT0fff(float *value, float target, float *speed, float acceleration, float deceleration, float maxSpeed);
extern void ShockBoltData_Free__FUi(unsigned int handle);
extern void ShockBoltData_Update__FUiP4VEC3(unsigned int handle, const VEC3 *pos);
extern void Walloper_DamageEnemies__FP4MobyPC4VEC3f17WEAPSTAT_DamageIDP6PLAYERb(Moby *moby, const VEC3 *pos, float radius, int damage, PLAYER *player, int push);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern void CAMSHAKE_VelocityImpulse__FPC4VEC3(const VEC3 *velocity);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void ShockWave_Create__FP15ShockwaveTroupePC4VEC3fPC15ShockwaveParamsP4MobyPFP4MobyPC4VEC3f_v(ShockwaveTroupe *troupe, const VEC3 *pos, float radius, const ShockwaveParams *params, Moby *moby, ShockwaveHitFn onHit);
extern void Walloper_ShockwaveDamageCallback__FP4MobyPC4VEC3f(Moby *moby, const VEC3 *pos, float radius);
extern void Walloper_DrawSphere__FPC4VEC3ffR2UV(const VEC3 *pos, float width, float height, UV *scroll);
extern unsigned int PROJECTILE_FindProjectilesInSphere__FPP4MobyUiPC4VEC3fP4Moby(Moby **found, unsigned int limit, const VEC3 *pos, float radius, Moby *ignored);

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.65661287e-10f);
}

static __inline__ int RandomIndex(int count)
{
    return count != 0 ? rand() % count : 0;
}

static __inline__ float SquareRoot(float x)
{
    return sqrtf(x);
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = SquareRoot(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *cosine = c;
    *sine = s;
}

static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float sine;
    float cosine;
    float across;

    out->z = rand() * 9.31322575e-10f - 1.0f;
    angle = rand() * 2.92583624e-09f - 3.14159274f;
    SinCos(angle, &sine, &cosine);
    across = SquareRoot(1.0f - out->z * out->z);
    out->x = cosine * across;
    out->y = sine * across;
}

static __inline__ void Attach(Wisp *wisp, const VEC3 *origin, const float *length, const WispConfig *config)
{
    wisp->origin = origin;
    wisp->length = length;
    wisp->config = config;
}

/* Emits a wisp that reaches from the centre of the sphere to its edge. */
static __inline__ void EmitWisp(void *group, const VEC3 *origin, const float *length, const WispConfig *config)
{
    int count;
    Wisp *wisp = PAR_Emit__FPiP9PAR_Groupi(&count, group, 1);

    if (count != 0) {
        RandomDirection(&wisp->direction);
        Attach(wisp, origin, length, config);
        wisp->uStart = config->frameWidth * RandomIndex((int)config->frameCount);
        wisp->uEnd = wisp->uStart + config->frameWidth;
        wisp->life = 1.0f;
    }
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Mix(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    float s = 1.0f - t;

    out->x = a->x * s + b->x * t;
    out->y = a->y * s + b->y * t;
    out->z = a->z * s + b->z * t;
}

static __inline__ void Scale(VEC3 *out, const VEC4 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static __inline__ void EmitSphere(int system, const DUST_SphereEmitter *emitter, float *time, float rate)
{
    float minimum = 0.0f;
    float old = *time;
    float now = old + rate;
    float step = 1.0f / rate;
    float whole = floorf(now);

    if (whole > minimum) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(system, emitter, (int)whole, (1.0f - old) * step, step);
        *time = now - whole;
    } else {
        *time = now;
    }
}

static __inline__ Projectile *GetProjectile(Moby *moby)
{
    Projectile *projectile = 0;

    if (moby->type->info->flags & 0x8000) {
        projectile = moby->state;
    }
    return projectile;
}

static __inline__ void Subtract(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Negate(VEC3 *out, const VEC4 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

/* Gives the vector unit length; fails when it is nearly zero. */
static __inline__ unsigned char Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length, scale;

    if (square < 9.53674316e-07f) {
        return 0;
    }
    length = sqrtf(square);
    scale = 1.0f / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
    return 1;
}

static __inline__ void Place(DUST_SphereEmitter *emitter, const VEC3 *a, const VEC3 *b, float t)
{
    VEC3 pos;

    Mix(&pos, a, b, t);
    Set(&emitter->center, pos.x, pos.y, pos.z);
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

/* Emits at a point on the way between two places; whether the places differ is tested but not used. */
static __inline__ void EmitBetween(int system, DUST_SphereEmitter *emitter, const VEC3 *from, const VEC3 *to, float t, float *time, float rate)
{
    int moved;

    Place(emitter, from, to, t);
    EmitSphere(system, emitter, time, rate);
    moved = DistanceSquared(from, to) > 0.0f;
}

void Walloper_PostAnimCB__FP4Moby(Moby *moby)
{
    WalloperState *state = moby->state;
    PLAYER *player = state->player;
    GadgetData *data = GADGET_GetData__FUi(6);
    unsigned int level = data->level;
    MATRIX4 matrix;

    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &matrix, 4, 1, 0);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&state->center, &matrix, &D_L03_002D8528);
    if (level >= 3) {
        unsigned int i;

        state->idleWidth = RandomRange(0.2f, 0.3f);
        for (i = 0; i < 1; i++)
            EmitWisp(state->wisps, &state->center, &state->idleWidth, &D_L03_002966F8);
    }
    if (moby->mode == 1) {
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            moby->timer = 0.0f;
            moby->mode = 0;
        }
    } else {
        int shrinking = 1;

        switch (player->state) {
        case 0x41:
        case 0x44:
        case 0x45: {
            float frames = MOBY_GetMobyAnimDuration__FPC4MobyUi(player->moby, 0x41) * 25.0f;

            state->width += D_L03_002D8538[level] * (1.0f / frames) * moby->anim->speed;
            if (state->width > D_L03_002D8538[level])
                state->width = D_L03_002D8538[level];
            state->height += D_L03_002D8538[level] * (1.0f / frames) * moby->anim->speed;
            if (state->height > D_L03_002D8538[level])
                state->height = D_L03_002D8538[level];
            if (player->state == 0x44 || player->state == 0x45)
                state->unk_D0 = 0;
            else
                state->unk_8C = 0;
            state->dustCount = 0.0f;
            state->sparkCount = 0.0f;
            state->slammed = 0;
            shrinking = 0;
            break;
        }
        case 0x42: {
            float duration;
            int i;

            if (GADGET_IsModInstalled__FUiUi(6, 13)) {
                int transformed;
                float t;

                player->forwardGain.target = moby->timer / 0.08f * (-60.0f * (1.0f / 25.0f)) + 54.0f * (1.0f / 25.0f);
                duration = 0.08f;
                transformed = GADGET_IsTransformed__FUi(6) != 0;
                for (t = 0.0f; t < 1.0f; t += 0.25f) {
                    DUST_SphereEmitter *emitter = &D_L03_00296758[transformed];

                    EmitBetween(D_L03_00296750, emitter, &state->lastPos, (VEC3 *)&moby->pos, t, &state->dustCount, 1.0f);
                }
                for (t = 0.0f; t < 1.0f; t += 0.25f) {
                    DUST_SphereEmitter *emitter = &D_L03_002967A0[transformed];

                    EmitBetween(D_L03_00296798, emitter, &state->lastPos, (VEC3 *)&moby->pos, t, &state->sparkCount, 1.0f);
                }
                Copy(&state->lastPos, (VEC3 *)&moby->pos);
            } else {
                player->forwardGain.target = moby->timer / 0.16f * (-24.0f * (1.0f / 25.0f)) + 18.0f * (1.0f / 25.0f);
                duration = 0.16f;
            }
            GU_AccelDescelFrameCorrect__FPffT0fff(&player->forwardGain.value, player->forwardGain.target, &player->forwardGain.speed, player->forwardGain.acceleration, player->forwardGain.deceleration, player->forwardGain.maxSpeed);
            moby->timer += 1.0f / 50.0f;
            if (moby->timer >= duration) {
                int i;

                player->nextState = 0x43;
                if (player->weapon != 0 && player->weapon->mode >= 4 && player->weapon->mode < 0xFE)
                    player->weapon->mode = 0;
                for (i = 0; i < state->boltCount; i++)
                    ShockBoltData_Free__FUi(state->bolts[i]);
                state->boltCount = 0;
            }
            state->width = D_L03_002D8538[level];
            state->height = D_L03_002D8538[level];
            shrinking = 0;
            Walloper_DamageEnemies__FP4MobyPC4VEC3f17WEAPSTAT_DamageIDP6PLAYERb(moby, &state->center, D_L03_002D8538[level] + 0.05f, level + 0x59, player, 0);
            for (i = 0; i < state->boltCount; i++)
                ShockBoltData_Update__FUiP4VEC3(state->bolts[i], &state->center);
            break;
        }
        case 0x46:
            if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) > 0.1f) {
                if (!state->slammed) {
                    VEC3 impulse;

                    Scale(&impulse, &PLAYER_GetAimMatrix__FP6PLAYER(player)->row[1], 40.0f);
                    CAMSHAKE_VelocityImpulse__FPC4VEC3(&impulse);
                    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L03_003DAD00, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(18, &state->center);
                    state->width = 0.0f;
                    state->height = 0.0f;
                    data->slams--;
                    state->slammed = 1;
                    MOBY_SetMeshGroupVisibility__FP4MobyUcb(moby, 2, 0);
                    MOBY_SetMeshGroupVisibility__FP4MobyUcb(moby, 3, 0);
                    ShockWave_Create__FP15ShockwaveTroupePC4VEC3fPC15ShockwaveParamsP4MobyPFP4MobyPC4VEC3f_v(&D_L03_003DDBE8, (VEC3 *)&moby->pos, 0.0f, &D_L03_002D8580, moby, Walloper_ShockwaveDamageCallback__FP4MobyPC4VEC3f);
                }
            } else {
                state->center.y += 0.25f;
                state->width -= 0.15f;
                state->height += 0.15f;
                shrinking = 0;
            }
            break;
        }
        if (shrinking && state->width > 0.0f && state->height > 0.0f) {
            float frames = MOBY_GetMobyAnimDuration__FPC4MobyUi(player->moby, 0x66) * 0.5f * 25.0f;

            state->width -= 1.0f / frames * moby->anim->speed;
            if (state->width < 0.0f)
                state->width = 0.0f;
            state->height -= 1.0f / frames * moby->anim->speed;
            if (state->height < 0.0f)
                state->height = 0.0f;
            MOBY_SetMeshGroupVisibility__FP4MobyUcb(moby, 2, 0);
            MOBY_SetMeshGroupVisibility__FP4MobyUcb(moby, 3, 0);
        }
        if (state->width > 0.0f && state->height > 0.0f) {
            if (level >= 3) {
                unsigned int i;

                for (i = 0; i < 3; i++)
                    EmitWisp(state->wisps, &state->center, &state->width, &D_L03_002966F8);
            } else {
                unsigned int i;

                for (i = 0; i < 3; i++)
                    EmitWisp(state->wisps, &state->center, &state->width, &D_L03_002966C0);
            }
            Walloper_DrawSphere__FPC4VEC3ffR2UV(&state->center, state->width, state->height, &state->scroll);
            if (GADGET_IsTransformed__FUi(6))
                MOBY_SetMeshGroupVisibility__FP4MobyUcb(moby, 3, 1);
            else
                MOBY_SetMeshGroupVisibility__FP4MobyUcb(moby, 2, 1);
        }
        {
            Moby *found[16];
            unsigned int count, i;

            count = PROJECTILE_FindProjectilesInSphere__FPP4MobyUiPC4VEC3fP4Moby(found, 16, &state->center, state->height, player->moby);
            if (count != 0) {
                for (i = 0; i < count; i++) {
                    Moby *hit = found[i];
                    Projectile *projectile = GetProjectile(hit);

                    if (projectile != 0) {
                        VEC3 direction;

                        Subtract(&direction, &moby->pos, &hit->pos);
                        direction.y = 0.0f;
                        if (!Normalize(&direction)) {
                            Negate(&direction, &hit->row[2]);
                        }
                        projectile->vtable->deflect((char *)projectile + projectile->vtable->deflectDelta, hit, &direction, 0, 0);
                    }
                }
            }
        }
    }
}
