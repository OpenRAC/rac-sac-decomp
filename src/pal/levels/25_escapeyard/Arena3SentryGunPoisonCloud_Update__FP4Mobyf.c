/* Arena3SentryGunPoisonCloud_Update__FP4Mobyf -- 1024 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the poison canister of the arena sentry gun: it rises, drops on its target and
 * then lies there poisoning everybody near it. It gives off smoke all the time.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 up;                                /* 0x20 */
    float up_w;
    VEC3 pos;                               /* 0x30 */
    float pos_w;
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    void *state;                            /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

typedef struct PoisonCloudState {
    VEC3 target;                            /* 0x00 */
    float smokeTime;                        /* 0x0C */
    unsigned int sound;                     /* 0x10 */
} PoisonCloudState;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
} PLAYER;

typedef struct PlayerRef { PLAYER *player; } PlayerRef;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    float pad_0C;
    Moby *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
} CollSurfaceInfo;

typedef struct MobyPoisonConfig {
    int unk_00;
    float damage;                           /* 0x04 */
} MobyPoisonConfig;

typedef struct SmokeConeEmitter {
    Moby *moby;                             /* 0x00 */
    float angle;                            /* 0x04 */
    const void *config;                     /* 0x08 */
} SmokeConeEmitter;

typedef struct PAR_SystemIdOrGroup {
    int system;                             /* 0x00 */
    void *group;                            /* 0x04 */
} PAR_SystemIdOrGroup;

typedef struct SoundHandle { int id[3]; } SoundHandle;

extern PlayerRef g_pActivePlayer;
extern int G_levelId;
extern const VEC3 G_UpVector;
extern MobyPoisonConfig D_L25_00299708;
extern const char D_L25_002D5B70[];
extern const SoundHandle D_L25_003DAE80;
extern int g_a3sgpc_poisonSmokeSystem;
extern float floorf(float x);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(int hazard, unsigned int level, int replay);
extern void MobyPoison_Spawn__FP4MobyPC16MobyPoisonConfig(Moby *moby, const MobyPoisonConfig *config);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern unsigned int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int arg9);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);
extern void EmitParticles__FP19PAR_SystemIdOrGroupPC16SmokeConeEmitteriff(PAR_SystemIdOrGroup *system, const SmokeConeEmitter *emitter, int count, float first, float step);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ float GetHazardDamage(int hazard)
{
    return ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(hazard, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

/* Poisons everybody near the canister, the player less than the others. */
static __inline__ void PoisonNearby(Moby *self)
{
    Moby *found[32];
    unsigned int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 32, &self->pos, 2.0f, 0x29, 1, 10, 1);
    unsigned int i;

    for (i = 0; i < count; i++) {
        PLAYER *player = g_pActivePlayer.player;

        if (found[i] == player->moby) {
            D_L25_00299708.damage = GetHazardDamage(0) * (1.0f / 25.0f) * 0.1f;
        } else {
            D_L25_00299708.damage = GetHazardDamage(1) / 25.0f;
        }
        MobyPoison_Spawn__FP4MobyPC16MobyPoisonConfig(found[i], &D_L25_00299708);
    }
}

static __inline__ int HitsGround(Moby *self, float *distance, float length)
{
    CollSurfaceInfo info;

    return MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(distance, &info, &self->pos, &self->up, length, 0x28, 0, 0, 0);
}

static __inline__ void EmitSmoke(int system, const SmokeConeEmitter *emitter, float *start, float step, float minimum)
{
    float rate = 1.0f / step;
    float old = *start;
    float time = old + step;
    float count;

    if ((count = floorf(time)) > minimum) {
        PAR_SystemIdOrGroup id;

        id.system = system;
        id.group = 0;
        EmitParticles__FP19PAR_SystemIdOrGroupPC16SmokeConeEmitteriff(&id, emitter, (int)count, (1.0f - old) * rate, rate);
        *start = time - count;
    } else {
        *start = time;
    }
}

void Arena3SentryGunPoisonCloud_Update__FP4Mobyf(Moby *self, float dt)
{
    PoisonCloudState *state = self->state;

    switch (self->mode) {
    case 0:
        PoisonNearby(self);
        self->timer -= 1.0f;
        if (self->timer < 0.0f) {
            MOBY_StopSound__FUi(state->sound);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    case 1:
        self->timer -= 1.0f;
        self->pos.y += 13.0f * (1.0f / 25.0f);
        if (self->timer < 0.0f) {
            Copy(&self->pos, &state->target);
            self->pos.y = 15.0f;
            self->mode = 2;
        }
        break;
    case 2: {
        float distance;

        self->pos.y -= 13.0f * (1.0f / 25.0f);
        if (self->pos.y <= -5.0f) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
        if (HitsGround(self, &distance, 13.0f * (1.0f / 25.0f))) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L25_003DAE80, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            self->mode = 0;
            AddScaled(&self->pos, &G_UpVector, -distance);
            self->timer = 250.0f;
        }
        break;
    }
    }
    {
        SmokeConeEmitter emitter;

        emitter.moby = self;
        emitter.angle = 3.14159274f;
        emitter.config = D_L25_002D5B70;
        EmitSmoke(g_a3sgpc_poisonSmokeSystem, &emitter, &state->smokeTime, 0.5f, 0.0f);
    }
}
