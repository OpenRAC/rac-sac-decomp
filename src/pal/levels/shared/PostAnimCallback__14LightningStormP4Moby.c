/* PostAnimCallback__14LightningStormP4Moby -- 3260 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Keeps the storm cloud above its moby, emits the cloud and its flashes, and
 * strikes a nearby target with lightning when the player attacks. The matrix copied
 * from the moby has its w column written again by the affine fix-up.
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
    VEC4 right;   /* 0x00 */
    VEC4 up;      /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

typedef struct MobyType {
    char pad_00[0x20];
    int unk_20; /* 0x20 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    MobyType *type; /* 0x40 */
    char pad_44[0x20];
    unsigned int flags; /* 0x64 */
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct DamageInfo {
    int mode;     /* 0x00 */
    float amount; /* 0x04 */
    int type;     /* 0x08 */
    int strength; /* 0x0C */
} DamageInfo;

typedef struct DUST_Config {
    float startSize;    /* 0x00 */
    float endSize;      /* 0x04 */
    float startSpread;  /* 0x08 */
    float endSpread;    /* 0x0C */
    char pad_10[0x18];
    unsigned int color; /* 0x28 */
    char pad_2C[0xC];
} DUST_Config;

typedef struct DUST_ConeEmitter {
    char pad_00[0x24];
    VEC3 pos;                  /* 0x24 */
    char pad_30[0xC];
    const DUST_Config *config; /* 0x3C */
    VEC3 velocity;             /* 0x40 */
    const MATRIX4 *parent;     /* 0x4C */
} DUST_ConeEmitter;

/* The registered particle system: its index in the system table. */
typedef struct ParticleSystemRef {
    int index; /* 0x00 */
} ParticleSystemRef;

typedef struct LightningTreeConfig {
    int unk_00;
    int unk_04;
    MATRIX4 matrix; /* 0x08 */
    float unk_48;
    float unk_4C;
    float minLength; /* 0x50 */
    float maxLength; /* 0x54 */
    char pad_58[0x20];
} LightningTreeConfig;

typedef struct LightningStormConfig {
    int duration; /* 0x00 */
    float scale;  /* 0x04 */
} LightningStormConfig;

typedef struct LightningStorm {
    char pad_00[0xC];
    const LightningStormConfig *config; /* 0x0C */
    MATRIX4 matrix;                     /* 0x10 */
    float cloudCount;                   /* 0x50 */
    float flashCount;                   /* 0x54 */
    unsigned char striking;             /* 0x58 */
    unsigned char triggered;            /* 0x59 */
    Moby *target;                       /* 0x5C */
    float height;                       /* 0x60 */
    float flashRate;                    /* 0x64 */
    unsigned char active;               /* 0x68 */
    unsigned int timer;                 /* 0x6C */
} LightningStorm;

typedef struct State1C {
    char pad_00[0x1C];
} State1C;

typedef struct State24 {
    char pad_00[0x24];
} State24;

typedef struct State40 {
    char pad_00[0x40];
} State40;

typedef struct PLAYER {
    char pad_000[0xAB8];
    const void *state;        /* 0xAB8 */
    char pad_ABC[0x48];
    State1C stateB04;         /* 0xB04 */
    State1C stateB20;         /* 0xB20 */
    State1C stateB3C;         /* 0xB3C */
    State1C stateB58;         /* 0xB58 */
    State1C stateB74;         /* 0xB74 */
    char pad_B90[0x134];
    State1C stateCC4;         /* 0xCC4 */
    char pad_CE0[0x64];
    const void *weaponState;  /* 0xD44 */
    char pad_D48[0x44];
    State40 stateD8C;         /* 0xD8C */
    State40 stateDCC;         /* 0xDCC */
    State40 stateE0C;         /* 0xE0C */
    State40 stateE4C;         /* 0xE4C */
    char pad_E8C[0x10];
    State24 stateE9C;         /* 0xE9C */
    State24 stateEC0;         /* 0xEC0 */
    State24 stateEE4;         /* 0xEE4 */
    char pad_F08[0x3C];
    State24 stateF44;         /* 0xF44 */
} PLAYER;

extern const VEC3 G_UpVector;
extern const VEC3 g_zeroVec3;
extern PLAYER *g_pActivePlayer;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern DamageInfo g_weaponstats_damageInfo[];
extern DUST_ConeEmitter cloudEmitter;
extern const DUST_Config D_L01_002AEAC8;
extern const DUST_Config D_L01_002AEB00;
extern ParticleSystemRef D_L01_0026CD68;
extern ParticleSystemRef D_L01_0026CDC0;
extern const SOUND_ASSET_HANDLE D_L01_003B0F98;
extern LightningTreeConfig g_lsLTConfig2;
extern LightningTreeConfig g_lsLTConfig_wmat;

extern int rand(void);
extern float sqrtf(float x);
extern float floorf(float x);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int system, const DUST_ConeEmitter *emitter, int count, float start, float step);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC4 *pos, float radius, int mask, int unk_t0, int unk_t1, int category);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern int MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(Moby *moby, float amount, int type, int strength, const VEC4 *pos, const VEC3 *direction, Moby *source);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC4 *pos);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *handle, float volume, float pitch, int loop, float range, unsigned char channel, int follow);
extern void LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(Moby *moby, const LightningTreeConfig *config);

static __inline__ void VEC_Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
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

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

/* Scales a vector to unit length and returns the length it had. */
static __inline__ float NormalizeLength(VEC3 *v)
{
    float length = Length(v);
    float inv = 1.0f / length;

    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
    return length;
}

/* Completes an upright matrix whose forward axis is already set. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, (const VEC3 *)&m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, (const VEC3 *)&m->right);
    m->up.w = 0.0f;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

static __inline__ float RandomUnit(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomTo(float max)
{
    return max * (rand() * (1.0f / 2147483648.0f));
}

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ void ScaleDust(DUST_Config *config, const LightningStormConfig *storm)
{
    config->endSpread *= storm->scale;
    config->startSpread *= storm->scale;
    config->endSize *= storm->scale;
    config->startSize *= storm->scale;
}

/* Emits as many particles as fit in the time gathered so far, and keeps the rest. */
static __inline__ void EmitConeOverTime(float *time, float rate, int system, const DUST_ConeEmitter *emitter)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float start = *time;
    float total = start + rate;
    float count = floorf(total);

    if (count > 0.0f) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(system, emitter, (int)count, (1.0f - start) * step, step);
        *time = total - count;
    } else {
        *time = total;
    }
}

static __inline__ const DamageInfo *GetDamageInfo(int index)
{
    return &g_weaponstats_damageInfo[index];
}

/* Picks the first valid moby around the storm and damages it. */
static __inline__ void StrikeTarget(LightningStorm *self, Moby *moby)
{
    Moby *mobys[12];
    unsigned int count;
    unsigned int i;

    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(mobys, 12, &moby->matrix.pos, 7.5f, 0x69, 1, 2, 1);
    for (i = 0; i < count; i++) {
        if (mobys[i] != moby && (mobys[i]->flags & 0x40F) == 1) {
            break;
        }
    }
    if (i < count) {
        self->target = mobys[i];
    } else {
        self->target = 0;
    }

    if (self->target && self->target->type && self->target->type->unk_20) {
        const VEC4 *pos = &moby->matrix.pos;
        VEC3 targetPos;
        VEC3 direction;
        const DamageInfo *damage;

        MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(self->target, &targetPos, 0, 0);
        VEC_Set(&direction, targetPos.x - pos->x, targetPos.y - pos->y - self->height, targetPos.z - pos->z);
        NormalizeLength(&direction);
        damage = GetDamageInfo(272);
        MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(self->target, damage->amount * 0.45f, damage->type, damage->strength, &moby->matrix.pos, &direction, moby);
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x2B, &self->target->matrix.pos);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L01_003B0F98, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
    self->striking = 0;
}

void PostAnimCallback__14LightningStormP4Moby(LightningStorm *self, Moby *moby)
{
    DUST_Config config;
    float facing;
    const PLAYER *player;
    const void *state;
    const void *weaponState;

    if (self->active) {
        self->height += 1.4f / 25.0f;
        if (self->height > 1.4f) {
            self->height = 1.4f;
        }

        cloudEmitter.pos.x = 0.0f;
        cloudEmitter.pos.y = self->height;
        cloudEmitter.pos.z = 0.0f;
        self->matrix.forward.x = moby->matrix.forward.x;
        self->matrix.forward.y = 0.0f;
        self->matrix.forward.z = moby->matrix.forward.z;
        BuildBasis(&self->matrix, &G_UpVector);
        Copy4(&self->matrix.pos, &moby->matrix.pos);
        SetAffine(&self->matrix);
        cloudEmitter.parent = &self->matrix;
        VEC_Copy(&cloudEmitter.velocity, &g_zeroVec3);

        config = D_L01_002AEAC8;
        ScaleDust(&config, self->config);
        config.color = COLOR_Lerp__FUiUif(0xFF444444, 0xFF666666, RandomUnit());
        facing = Dot(&GetCameraMatrix()->forward, &self->matrix.up);
        if (facing < -0.15f) {
            config.color = (config.color & 0xFFFFFF) | 0x20000000;
        }
        cloudEmitter.config = &config;
        EmitConeOverTime(&self->cloudCount, 1.0f, D_L01_0026CD68.index, &cloudEmitter);

        config = D_L01_002AEB00;
        ScaleDust(&config, self->config);
        cloudEmitter.config = &config;
        if (facing < -0.15f) {
            config.color = (config.color & 0xFFFFFF) | 0x20000000;
        }
        if (self->timer % 15 == 0) {
            self->flashRate = RandomTo(0.5f);
        }
        EmitConeOverTime(&self->flashCount, RandomTo(self->flashRate), D_L01_0026CDC0.index, &cloudEmitter);

        player = g_pActivePlayer;
        state = player->state;
        weaponState = player->weaponState;
        if (state == &player->stateB04 || state == &player->stateB20 || state == &player->stateB3C
            || state == &player->stateB58 || state == &player->stateB74 || state == &player->stateCC4
            || weaponState == &player->stateD8C || weaponState == &player->stateDCC
            || weaponState == &player->stateE0C || weaponState == &player->stateE4C
            || weaponState == &player->stateE9C || weaponState == &player->stateEC0
            || weaponState == &player->stateEE4 || weaponState == &player->stateF44) {
            if (!self->triggered) {
                self->striking = 1;
            }
            self->triggered = 1;
        } else {
            self->triggered = 0;
        }

        if (self->striking) {
            StrikeTarget(self, moby);
        }

        if (self->target && (self->target->flags & 0xF) != 1) {
            self->target = 0;
            self->striking = 0;
            self->triggered = 0;
        }

        if (self->triggered && self->target) {
            const VEC4 *pos = &moby->matrix.pos;
            VEC3 targetPos;
            VEC3 direction;
            float distance;

            MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(self->target, &targetPos, 0, 0);
            VEC_Set(&direction, targetPos.x - pos->x, targetPos.y - pos->y - self->height, targetPos.z - pos->z);
            distance = NormalizeLength(&direction);

            g_lsLTConfig_wmat = g_lsLTConfig2;
            VEC_Copy((VEC3 *)&g_lsLTConfig_wmat.matrix.forward, &direction);
            BuildBasis(&g_lsLTConfig_wmat.matrix, &G_UpVector);
            VEC_Copy((VEC3 *)&g_lsLTConfig_wmat.matrix.pos, (const VEC3 *)&moby->matrix.pos);
            g_lsLTConfig_wmat.matrix.pos.y += self->height;
            g_lsLTConfig_wmat.minLength *= distance / 7.5f;
            g_lsLTConfig_wmat.maxLength *= distance / 7.5f;
            LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(moby, &g_lsLTConfig_wmat);
        }
    }
}
