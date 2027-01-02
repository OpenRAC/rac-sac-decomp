/* LightingUmbrella_PostAnim__FP4Moby -- 5164 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the lightning umbrella once its pose is known: keeps the list of targets and
 * the reticle, runs small bolts over the ribs while it is charged, and on release
 * strikes the targets one after the other with bolts, damage, light and clouds.
 *
 * The player flags are fetched but never read.
 * The copy of the bone axis used to rotate the matrix rows is stored and never read again.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float z;                        /* 0x04 */
} VEC2;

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

typedef struct MATRIX3 {
    VEC3 right;                     /* 0x00 */
    VEC3 up;                        /* 0x0C */
    VEC3 forward;                   /* 0x18 */
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct PLAYER {
    char pad_00[0x40];
    MATRIX4 aim;                    /* 0x40 */
} PLAYER;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
} Moby;

typedef struct EffectCallbackManager {
    void *first;                    /* 0x00 */
} EffectCallbackManager;

typedef struct Reticle {
    char data[0x28];                /* 0x00 */
} Reticle;

typedef struct UmbrellaState {
    PLAYER *player;                 /* 0x00 */
    EffectCallbackManager effects;  /* 0x04 */
    Moby *target;                   /* 0x08 */
    int cooldown;                   /* 0x0C */
    unsigned int bolt;              /* 0x10 */
    unsigned int charge;            /* 0x14 */
    int lockFrames;                 /* 0x18 */
    int strikeFrames;               /* 0x1C */
    Moby *targets[6];               /* 0x20 */
    unsigned int targetCount;       /* 0x38 */
    int sound;                      /* 0x3C */
    Reticle reticle;                /* 0x40 */
    float cloudCount;               /* 0x68 */
} UmbrellaState;

typedef struct PlayerFlags {
    unsigned int word;              /* 0x00 */
    char pad_04[0xC];
} PlayerFlags;

typedef struct GadgetData {
    char pad_00[0x5C];
    int level;                      /* 0x5C */
} GadgetData;

typedef struct LightningTreeConfig {
    char pad_00[8];
    VEC4 right;                     /* 0x08 */
    VEC4 up;                        /* 0x18 */
    VEC4 forward;                   /* 0x28 */
    VEC4 pos;                       /* 0x38 */
    char pad_48[8];
    float unk_50;                   /* 0x50 */
    float unk_54;                   /* 0x54 */
    char pad_58[0x20];
} LightningTreeConfig;

typedef struct MobyShockedConfig {
    char data[0x20];                /* 0x00 */
} MobyShockedConfig;

typedef struct RibBones {
    int tip;                        /* 0x00 */
    int unk_04;                     /* 0x04 */
    int unk_08;                     /* 0x08 */
} RibBones;

typedef struct HelpEntry {
    const char *text;               /* 0x00 */
    int id;                         /* 0x04 */
    unsigned int flags;             /* 0x08 */
    unsigned char unk_0C;           /* 0x0C */
    unsigned char unk_0D;           /* 0x0D */
} HelpEntry;

typedef struct DamageInfo {
    int mode;                       /* 0x00 */
    float value;                    /* 0x04 */
    int type;                       /* 0x08 */
    int strength;                   /* 0x0C */
} DamageInfo;

typedef struct SoundHandle {
    unsigned int bank;              /* 0x00 */
    unsigned int id;                /* 0x04 */
} SoundHandle;

typedef struct DUST_ConeEmitter {
    MATRIX3 matrix;                 /* 0x00 */
    VEC3 pos;                       /* 0x24 */
    char pad_30[0x1C];
    Moby *parent;                   /* 0x4C */
} DUST_ConeEmitter;

typedef struct FLASH_EmitterConfig {
    int field_00;
} FLASH_EmitterConfig;

typedef struct FlashParticle {
    float scale;                    /* 0x00 */
    VEC3 pos;                       /* 0x04 */
    const FLASH_EmitterConfig *config;  /* 0x10 */
} FlashParticle;

typedef struct ParticleSystemRef {
    int index;                      /* 0x00 */
} ParticleSystemRef;

typedef struct PLAYER_AutoAimConfig PLAYER_AutoAimConfig;
typedef struct ContagiousChargeConfig ContagiousChargeConfig;

#define GADGET_LIGHTNING_UMBRELLA 0x10
#define MOD_CONTAGIOUS_CHARGE 0x1C
#define RIB_COUNT 6

extern VEC3 G_UpVector;
extern PLAYER_AutoAimConfig D_L01_003AFF08;
extern LightningTreeConfig D_L01_003AFF28[];    /* rib bolts by gadget level */
extern LightningTreeConfig D_L01_003B02E8[];    /* strikes by gadget level */
extern LightningTreeConfig D_L01_003B06A8;      /* strike without a target */
extern VEC3 D_L01_003B0720[RIB_COUNT];          /* rib directions */
extern SoundHandle D_L01_003B0780;
extern LightningTreeConfig D_L01_003B1F18[RIB_COUNT];   /* current rib bolts */
extern LightningTreeConfig D_L01_003B21E8[RIB_COUNT];   /* current strikes */
extern RibBones D_L01_0026C358[RIB_COUNT];
extern MobyShockedConfig D_L01_0026C3A0[RIB_COUNT];
extern ParticleSystemRef D_L01_0026C2B4;        /* dust system */
extern int D_L01_0026C460;                      /* flash system */
extern FLASH_EmitterConfig D_L01_0026C468;
extern ContagiousChargeConfig D_L01_0026C4B0;
extern MobyShockedConfig D_L01_002AC6E0;
extern HelpEntry D_L01_002AC788[3];
extern DamageInfo g_weaponstats_damageInfo[];
extern DUST_ConeEmitter g_lightningUmbrella_cloudEmitter;
extern DUST_ConeEmitter g_lightningUmbrella_cloudEmitter2;

extern float sqrtf(float x);
extern float floorf(float x);
extern int rand(void);
extern PlayerFlags PLAYER_GetFlags__FP6PLAYER(PLAYER *player);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int a, unsigned int b, float t);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out,
    unsigned int bone, int a, int b);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out,
    unsigned int bone, int a, int b);
extern void MOBY_GetBoneModelPos__FPC4MobyP4VEC3Ui(const Moby *moby, VEC3 *out, unsigned int bone);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict,
    int useBone);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby,
    const SoundHandle *handle, float volume, float pitch, int a, float distance, unsigned char b,
    int c);
extern int PLAYER_AutoAim__FP6PLAYERiPP4MobyP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(
    PLAYER *player, int max, Moby **targets, VEC3 *dir, const MATRIX4 *aim, const VEC3 *from,
    float range, int firstPerson, const PLAYER_AutoAimConfig *config);
extern void Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(Reticle *reticle, int locked,
    void *target, int type);
extern void Reticle_RenderScreen__FP7ReticlePC4VEC3if(Reticle *reticle, const VEC3 *pos, int layer,
    float scale);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *out, const MATRIX4 *m);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern void LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(Moby *moby,
    const LightningTreeConfig *config);
extern void MobyShocked_SpawnNoSparks__FP4MobyPC17MobyShockedConfigb(Moby *moby,
    const MobyShockedConfig *config, int sound);
extern void MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(
    Moby *moby, const MobyShockedConfig *config, float damage, unsigned int gadget, PLAYER *player,
    int strength, Moby *source, int sound);
extern void ContagiousCharge_Spawn__FP4MobyPC22ContagiousChargeConfigUiT0(Moby *moby,
    const ContagiousChargeConfig *config, unsigned int count, Moby *source);
extern void LIGHT_DynamicPointLight__FPC4VEC3Uif(const VEC3 *pos, unsigned int color, float radius);
extern int WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyP6PLAYERUiiiiT0Pb(
    const VEC3 *center, float radius, int damageId, Moby *source, PLAYER *player,
    unsigned int gadget, int formFlags, int typeFlags, int ignoreFlags, const VEC3 *from,
    unsigned char *hit);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a, int b);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int system, const DUST_ConeEmitter *emitter,
    int count, float start, float step);
extern void HoloDisguise_Destroy__Fv(void);
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC3 *pos, float radius, unsigned int flags);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

static __inline__ const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

static __inline__ const unsigned int *Max(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? b : a;
}

static __inline__ unsigned int AtMost(const unsigned int *value, unsigned int most)
{
    return *Min(value, &most);
}

static __inline__ unsigned int AtLeast(unsigned int least, const unsigned int *value)
{
    const unsigned int *larger = Max(&least, value);

    return *larger;
}

/* A release strikes once for every charge, and at least once. */
static __inline__ unsigned int StrikeLimit(const UmbrellaState *state)
{
    return AtLeast(1, &state->charge);
}

static __inline__ float Random(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Rotate(VEC3 *out, const MATRIX3 *m, const VEC3 *v)
{
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(out, m, v);
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float sum = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(sum < 9.5367431640625e-07f)) {
        float inv = 1.0f / sqrtf(sum);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

/* Completes the side and up axes of a matrix whose forward axis is set. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross((VEC3 *)&m->right, up, (VEC3 *)&m->forward);
    m->right.w = 0.0f;
    Normalize((VEC3 *)&m->right);
    Cross((VEC3 *)&m->up, (VEC3 *)&m->forward, (VEC3 *)&m->right);
    m->up.w = 0.0f;
}

/* Gives up the target unless it lies in front of the umbrella. */
static __inline__ void DropTargetBehind(const Moby *self, UmbrellaState *state)
{
    VEC2 facing;
    VEC2 toTarget;

    facing.x = self->matrix.right.x;
    facing.z = self->matrix.right.z;
    {
        float inv = 1.0f / sqrtf(facing.x * facing.x + facing.z * facing.z);

        facing.x = inv * facing.x;
        facing.z = inv * facing.z;
    }
    {
        const Moby *target = state->target;
        float sum;

        toTarget.x = target->matrix.pos.x - self->matrix.pos.x;
        toTarget.z = target->matrix.pos.z - self->matrix.pos.z;
        sum = toTarget.x * toTarget.x + toTarget.z * toTarget.z;
        if (sum < 9.5367431640625e-07f) {
            toTarget.x = facing.x;
            toTarget.z = facing.z;
        } else {
            float inv = 1.0f / sqrtf(sum);

            toTarget.x = inv * toTarget.x;
            toTarget.z = inv * toTarget.z;
        }
    }
    if (facing.x * toTarget.x + facing.z * toTarget.z < 0.8f)
        state->target = 0;
}

static __inline__ void Swap(Moby **a, Moby **b)
{
    Moby *moby = *a;

    *a = *b;
    *b = moby;
}

/* Emits the whole particles due this frame and keeps the fraction. */
static __inline__ void EmitAtRate(int system, const DUST_ConeEmitter *emitter, float *count,
                                  float rate)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float old = *count;
    float total = old + rate;
    float whole = floorf(total);

    if (whole > 0.0f) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(system, emitter, (int)whole, (1.0f - old) * step,
                                                 step);
        *count = total - whole;
    } else {
        *count = total;
    }
}

static __inline__ const DamageInfo *GetDamageInfo(int index)
{
    return &g_weaponstats_damageInfo[index];
}

/* A random number from 0 up to, but not including, the limit. */
static __inline__ int RandomBelow(int limit)
{
    return rand() % limit;
}

static __inline__ void EmitFlash(int system, const FLASH_EmitterConfig *config, const VEC3 *pos)
{
    int count;
    FlashParticle *flash = PAR_Emit__FPiii(&count, system, 1);

    if (count) {
        flash->scale = 1.0f;
        flash->pos = *pos;
        flash->config = config;
    }
}

void LightingUmbrella_PostAnim__FP4Moby(Moby *self)
{
    UmbrellaState *state = self->state;
    PLAYER *player = state->player;
    PlayerFlags flags = PLAYER_GetFlags__FP6PLAYER(player);
    GadgetData *gadget = GADGET_GetData__FUi(GADGET_LIGHTNING_UMBRELLA);
    MATRIX4 muzzle;

    if (MOBY_GetMobyAnim__FPC4Moby(self) == 4)
        self->color = COLOR_Lerp__FUiUif(0xFFFFFFFF, 0x99FF5599, Random());
    else
        self->color = COLOR_Lerp__FUiUif(0xFF000000, 0x00FFFFFF, Random());

    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &muzzle, 2, 1, 0);
    {
        VEC3 axis;

        Copy(&axis, (VEC3 *)&muzzle.forward);
        Copy((VEC3 *)&muzzle.forward, (VEC3 *)&muzzle.right);
        Copy((VEC3 *)&muzzle.right, (VEC3 *)&muzzle.up);
        Copy((VEC3 *)&muzzle.up, &axis);
    }

    if (state->strikeFrames == 0)
        state->targetCount =
            PLAYER_AutoAim__FP6PLAYERiPP4MobyP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(
                player, 6, state->targets, (VEC3 *)&muzzle.forward, &player->aim,
                (VEC3 *)&muzzle.pos, 10.0f, 0, &D_L01_003AFF08);
    if (state->targetCount) {
        state->target = state->targets[0];
        Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(&state->reticle, 1, state->target, 1);
        state->lockFrames = 25;
    }

    if (state->charge) {
        if (state->strikeFrames == 0) {
            MATRIX3 pose;
            int i;

            VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&pose, &self->matrix);
            for (i = 0; i < RIB_COUNT; i++) {
                D_L01_003B1F18[i] = D_L01_003AFF28[gadget->level];
                Rotate((VEC3 *)&D_L01_003B1F18[i].forward, &pose, &D_L01_003B0720[i]);
                BuildBasis((MATRIX4 *)&D_L01_003B1F18[i].right, &G_UpVector);
                MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(
                    self, (VEC3 *)&D_L01_003B1F18[i].pos, D_L01_0026C358[i].tip, 1, 0);
            }
            if (state->bolt == 0)
                state->bolt = 8;
            state->bolt--;
            if (state->bolt < RIB_COUNT && state->bolt <= state->charge) {
                LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(self, &D_L01_003B1F18[state->bolt]);
                MobyShocked_SpawnNoSparks__FP4MobyPC17MobyShockedConfigb(
                    self, &D_L01_0026C3A0[state->bolt], 1);
            }
            LIGHT_DynamicPointLight__FPC4VEC3Uif((VEC3 *)&self->matrix.pos, 0xFFFFC080, 2.5f);
        }
    }

    {
        VEC3 pos;

        if (state->target) {
            MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(state->target, &pos, 1, 0);
            Reticle_RenderScreen__FP7ReticlePC4VEC3if(&state->reticle, &pos, 0, 1.0f);
            {
                int found = 0;
                unsigned int i;

                if ((state->target->flags & 0x40F) == 1) {
                    for (i = 0; i < state->targetCount; i++) {
                        if (state->target == state->targets[i]) {
                            found = 1;
                            break;
                        }
                    }
                    if (!found) {
                        state->targets[state->targetCount] = state->targets[0];
                        state->targets[0] = state->target;
                        state->targetCount++;
                    }
                } else {
                    state->target = 0;
                }
            }
        } else if (state->targetCount) {
            MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(state->targets[0], &pos, 1, 0);
            Reticle_RenderScreen__FP7ReticlePC4VEC3if(&state->reticle, &pos, 0, 1.0f);
        }
    }

    if (state->lockFrames)
        state->lockFrames--;
    else
        state->target = 0;

    if (state->target)
        DropTargetBehind(self, state);

    if (state->strikeFrames) {
        unsigned int index;
        unsigned int strike;

        if (state->charge) {
            state->targetCount = *Min(&state->targetCount, &state->charge);
        } else {
            state->targetCount = AtMost(&state->targetCount, 1);
        }
        {
            unsigned int i;

            for (i = 0; i < state->targetCount; i++) {
                if (state->targets[i] == state->target) {
                    Swap(&state->targets[i], &state->targets[0]);
                    state->targetCount = AtLeast(1, &state->targetCount);
                    break;
                }
            }
        }

        strike = 0;
        for (index = 0; index < state->targetCount && strike < StrikeLimit(state);
             index = (index + 1) % state->targetCount) {
            strike++;
            if ((state->targets[index]->flags & 0x40F) == 1) {
                VEC3 dir;
                VEC3 targetPos;
                float distance;

                MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(state->targets[index], &targetPos, 0, 0);
                Subtract(&dir, &targetPos, (VEC3 *)&muzzle.pos);
                distance = Length(&dir);
                Scale(&dir, &dir, 1.0f / distance);
                if (state->strikeFrames == 9) {
                    int damageId = GADGET_GetData__FUi(GADGET_LIGHTNING_UMBRELLA)->level + 0x110;
                    unsigned char hit;

                    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
                        state->targets[index], &D_L01_003B0780, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                    hit = 0;
                    WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyP6PLAYERUiiiiT0Pb(
                        (VEC3 *)&state->targets[index]->matrix.pos, 1.0f, damageId, self, player,
                        GADGET_LIGHTNING_UMBRELLA, 0x29, 1, 0xAE3E, (VEC3 *)&self->matrix.pos,
                        &hit);
                    if (!HUDHELP_IsHelpShowing__Fv() && hit && Random() < 0.1f) {
                        const HelpEntry *help = &D_L01_002AC788[RandomBelow(3)];

                        HUDHELP_showHelp__FPCciUibT3(help->text, help->id, help->flags,
                                                     help->unk_0C != 0, help->unk_0D != 0);
                    }
                    if (GADGET_IsModInstalled__FUiUi(GADGET_LIGHTNING_UMBRELLA,
                                                     MOD_CONTAGIOUS_CHARGE)) {
                        ContagiousCharge_Spawn__FP4MobyPC22ContagiousChargeConfigUiT0(
                            state->targets[index], &D_L01_0026C4B0, 3, self);
                    } else {
                        const DamageInfo *info = GetDamageInfo(0x118);

                        MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(
                            state->targets[index], &D_L01_002AC6E0, info->value,
                            GADGET_LIGHTNING_UMBRELLA, player, info->strength, self, 1);
                    }
                    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x2B, &targetPos);
                }
                EmitFlash(D_L01_0026C460, &D_L01_0026C468, (VEC3 *)&muzzle.pos);
                LIGHT_DynamicPointLight__FPC4VEC3Uif((VEC3 *)&self->matrix.pos, 0xFFFFC080,
                                                     10.0f);
                D_L01_003B21E8[strike] = D_L01_003B02E8[gadget->level];
                Copy((VEC3 *)&D_L01_003B21E8[strike].forward, &dir);
                BuildBasis((MATRIX4 *)&D_L01_003B21E8[strike].right, &G_UpVector);
                if (strike != 1)
                    Copy((VEC3 *)&D_L01_003B21E8[strike].pos,
                         (VEC3 *)&D_L01_003B1F18[strike].pos);
                else
                    Copy((VEC3 *)&D_L01_003B21E8[strike].pos, (VEC3 *)&muzzle.pos);
                D_L01_003B21E8[strike].unk_50 *= distance / 10.0f;
                D_L01_003B21E8[strike].unk_54 *= distance / 10.0f;
                LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(self, &D_L01_003B21E8[strike]);
                if (gadget->level) {
                    DUST_ConeEmitter *cloud = &g_lightningUmbrella_cloudEmitter2;

                    Copy(&cloud->pos, (VEC3 *)&muzzle.pos);
                    cloud->parent = 0;
                    EmitAtRate(D_L01_0026C2B4.index, cloud, &state->cloudCount, 10.0f);
                }
            }
        }

        if (state->targetCount == 0) {
            D_L01_003B21E8[0] = D_L01_003B06A8;
            Copy((VEC3 *)&D_L01_003B21E8[0].forward, (VEC3 *)&muzzle.forward);
            BuildBasis((MATRIX4 *)&D_L01_003B21E8[0].right, &G_UpVector);
            Copy((VEC3 *)&D_L01_003B21E8[0].pos, (VEC3 *)&muzzle.pos);
            LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(self, &D_L01_003B21E8[0]);
            HoloDisguise_Destroy__Fv();
            if (gadget->level) {
                DUST_ConeEmitter *cloud = &g_lightningUmbrella_cloudEmitter2;

                VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&cloud->matrix, &muzzle);
                Copy(&cloud->pos, (VEC3 *)&muzzle.pos);
                cloud->parent = 0;
                EmitAtRate(D_L01_0026C2B4.index, cloud, &state->cloudCount, 10.0f);
            }
        }
        GU_DamageBreakables__FPC4VEC3fUi((VEC3 *)&muzzle.pos, 1.0f, 0);
        state->strikeFrames--;
        if (state->strikeFrames == 0) {
            state->charge = 0;
            state->targetCount = 0;
            state->target = 0;
        }
    }

    if (gadget->level && state->charge) {
        DUST_ConeEmitter *cloud = &g_lightningUmbrella_cloudEmitter;

        cloud->parent = self;
        MOBY_GetBoneModelPos__FPC4MobyP4VEC3Ui(self, &cloud->pos,
                                               D_L01_0026C358[RandomBelow(RIB_COUNT)].tip);
        EmitAtRate(D_L01_0026C2B4.index, cloud, &state->cloudCount, 1.0f);
    }
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
}
