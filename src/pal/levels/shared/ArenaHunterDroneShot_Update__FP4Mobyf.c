/* ArenaHunterDroneShot_Update__FP4Mobyf -- 2080 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the hunter drone's shot forward, burns the mobys it touches, shrinks it
 * after each hit and emits its trail. The shot is destroyed when it is too old
 * or too small.
 *
 * The retail code itself copies the position of a touched moby and never reads
 * it, tests the expired flag again after the early return, and scales the first
 * particle size set twice; all three are kept.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MobyType {
    char pad_00[0x20];
    int field_20;                   /* 0x20 */
} MobyType;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct DroneShotState {
    float speed;                    /* 0x00 */
    float emitTrail;                /* 0x04 */
    float emitCore;                 /* 0x08 */
    float emitGlow;                 /* 0x0C */
    float emitSmoke;                /* 0x10 */
    float scale;                    /* 0x14 */
    float targetScale;              /* 0x18 */
    Moby *hits[32];                 /* 0x1C */
    unsigned int hitCount;          /* 0x9C */
} DroneShotState;

typedef struct DustParams {
    float size[4];                  /* 0x00 */
    float field_10[10];             /* 0x10 */
} DustParams;

typedef struct DUST_ConeEmitter {
    char pad_00[0x24];
    VEC3 pos;                       /* 0x24 */
    char pad_30[0xC];
    const DustParams *params;       /* 0x3C */
    char pad_40[0xC];
    Moby *parent;                   /* 0x4C */
} DUST_ConeEmitter;

typedef struct CollSurfaceInfo {
    int field_00[8];                /* 0x00 */
} CollSurfaceInfo;

typedef struct RayHit {
    float distance;                 /* 0x00 */
} RayHit;

typedef struct SoundHandle {
    int id;                         /* 0x00 */
} SoundHandle;

typedef struct MobyFlameConfig MobyFlameConfig;
typedef struct MobyFlameEffect MobyFlameEffect;
struct PLAYER;

extern int G_levelId;
extern const MobyFlameConfig D_L03_002D4878;
extern const MobyFlameEffect G_mobyFlameDefaultEffect;
extern SoundHandle D_L03_003D5DC0;
extern const DustParams D_L03_002D4808;
extern const DustParams D_L03_002D4840;
extern int D_L03_00294B10;
extern int D_L03_00294B14;
extern DUST_ConeEmitter D_L03_00294B18;

extern float floorf(float x);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags,
    int ignoreFlags, int category);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int a, unsigned int b,
                                                  unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int a, unsigned int b,
                                                  unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int a, unsigned int b,
                                              unsigned int level, int replay);
extern void MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
    Moby *moby, const MobyFlameConfig *config, float damage, unsigned int duration,
    struct PLAYER *player, int strength, int spread, const MobyFlameEffect *effect,
    const VEC3 *pos);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c,
    int d);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(
    float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int a,
    int b, const Moby *ignore, unsigned int c, unsigned int d);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int bank, const DUST_ConeEmitter *emitter,
                                                     int count, float first, float step);

static __inline__ void SetVector(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void CopyVector(VEC3 *v, const VEC3 *from)
{
    v->x = from->x;
    v->y = from->y;
    v->z = from->z;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *dir, float amount)
{
    v->x += dir->x * amount;
    v->y += dir->y * amount;
    v->z += dir->z * amount;
}

/* Emits the whole particles that have built up and keeps the
 * fraction. */
static __inline__ void EmitAtRate(const int *bankId, const DUST_ConeEmitter *emitter, float *carry,
                                  float rate)
{
    if (rate > 0.0f) {
        float step = 1.0f / rate;
        float start = *carry;
        int bank = *bankId;
        float total = start + rate;
        float count = floorf(total);

        if (count > 0.0f) {
            EmitParticles__FiPC16DUST_ConeEmitteriff(bank, emitter, (int)count,
                                                     (1.0f - start) * step, step);
            *carry = total - count;
        } else {
            *carry = total;
        }
    }
}

#define ATTACKER_ID 0x1F07C161
#define ATTACK_ID 0x4C2C922C

/* Whether something blocks the ray. */
static __inline__ unsigned char CastRay(float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir,
                                        float length)
{
    return MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(
        hit, info, from, dir, length, 0x69, 1, 0, 0, 0);
}

/* Burns the mobys the shot touches, each one once, and shrinks the shot. */
static __inline__ void HitMobys(Moby *self, DroneShotState *state, int expired)
{
    Moby *found[32];
    VEC4 hitPos;
    CollSurfaceInfo surface;
    int count;
    int i;

    if (state->hitCount < 32) {
        count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
            found, 32, (VEC3 *)&self->pos, state->scale * 0.6f, 0x29, 1, 10, 1);
        if (count != 0) {
            for (i = 0; i < count; i++) {
                int known = 0;
                unsigned int j;

                for (j = 0; j < state->hitCount; j++) {
                    if (state->hits[j] == found[i]) {
                        known = 1;
                        break;
                    }
                }
                if (!known) {
                    state->hits[state->hitCount++] = found[i];
                    CopyVector((VEC3 *)&hitPos, (VEC3 *)&found[i]->pos);
                    hitPos.w = 1.0f;
                    if (!expired) {
                        Moby *target = found[i];

                        if (target->type->field_20 != 0) {
                            float damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(
                                ATTACKER_ID, ATTACK_ID, G_levelId, GLOBALVARS_IsInReplayMode__Fv()) * (1.0f / 25.0f);
                            int strength = ENEMYSTATS_GetAttackStrength__FUiUiUib(
                                ATTACKER_ID, ATTACK_ID, G_levelId, GLOBALVARS_IsInReplayMode__Fv());

                            ENEMYSTATS_GetAttackType__FUiUiUib(
                                ATTACKER_ID, ATTACK_ID, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
                            MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
                                target, &D_L03_002D4878, damage, 40, 0, strength, 1,
                                &G_mobyFlameDefaultEffect, 0);
                            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(7, (VEC3 *)&self->pos);
                            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
                                self, &D_L03_003D5DC0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                        }
                    }
                    state->targetScale = state->scale - 0.25f;
                }
            }
        } else {
            RayHit hit = { 0.0f };

            if (CastRay(&hit.distance, &surface, (VEC3 *)&self->pos, (VEC3 *)&self->up, state->scale * 0.6f * 0.5f))
                state->targetScale = state->scale - 0.25f;
        }
    }
}

void ArenaHunterDroneShot_Update__FP4Mobyf(Moby *self, float dt)
{
    DroneShotState *state = self->state;
    int expired = 0;

    self->timer += dt;
    if (self->timer >= 10.0f || state->scale <= 0.51f)
        expired = 1;
    if (expired) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }

    HitMobys(self, state, expired);
    AddScaled((VEC3 *)&self->pos, (VEC3 *)&self->up, state->speed);
    if (state->targetScale < state->scale)
        state->scale -= 1.0f / 25.0f;

    {
        DustParams outer;
        DustParams inner;

        outer = D_L03_002D4808;
        outer.size[0] *= state->scale;
        outer.size[1] *= state->scale;
        outer.size[2] *= state->scale;
        outer.size[3] *= state->scale;
        /* The second set is copied, but the first one is scaled again. */
        inner = D_L03_002D4840;
        outer.size[0] *= state->scale;
        outer.size[1] *= state->scale;
        outer.size[2] *= state->scale;
        outer.size[3] *= state->scale;

        D_L03_00294B18.parent = self;
        SetVector(&D_L03_00294B18.pos, 0.0f, 0.0f, 0.0f);
        D_L03_00294B18.params = &outer;
        EmitAtRate(&D_L03_00294B10, &D_L03_00294B18, &state->emitTrail, 0.5f);

        SetVector(&D_L03_00294B18.pos, 0.0f, 0.0f, 0.0f);
        D_L03_00294B18.params = &outer;
        EmitAtRate(&D_L03_00294B14, &D_L03_00294B18, &state->emitCore, 0.25f);

        AddScaled(&D_L03_00294B18.pos, (VEC3 *)&self->forward, 0.1f);
        D_L03_00294B18.params = &inner;
        EmitAtRate(&D_L03_00294B10, &D_L03_00294B18, &state->emitGlow, 0.5f);

        D_L03_00294B18.parent = 0;
        CopyVector(&D_L03_00294B18.pos, (VEC3 *)&self->pos);
        D_L03_00294B18.params = &outer;
        EmitAtRate(&D_L03_00294B10, &D_L03_00294B18, &state->emitSmoke, 1.0f);
    }
}
