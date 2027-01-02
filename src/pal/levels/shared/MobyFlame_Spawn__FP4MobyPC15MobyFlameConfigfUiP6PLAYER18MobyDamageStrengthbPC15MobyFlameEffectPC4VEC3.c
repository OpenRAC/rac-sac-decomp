/* MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3 -- 504 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets a moby on fire. A flame that already burns on it is refreshed when asked
 * for, otherwise a new flame actor is spawned; the spark effect plays at most
 * once every eight frames.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MobyFlameConfig {
    int unk_00;                     /* 0x00 */
    float unk_04;                   /* 0x04 */
} MobyFlameConfig;

typedef struct MobyFlameEffect {
    char pad_00[0x20];
    int firecracker;                /* 0x20 */
} MobyFlameEffect;

struct Moby;
struct PLAYER;

typedef struct MobyFlame {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    void *vtbl;                     /* 0x08 */
    char pad_0C[0x14];
    unsigned int effectFrame;       /* 0x20 */
    int unk_24;                     /* 0x24 */
    char pad_28[0x4];
    struct Moby *moby;              /* 0x2C */
    char pad_30[0x4];
    float unk_34;                   /* 0x34 */
    char pad_38[0x20];
    struct MobyFlame *next;         /* 0x58 */
} MobyFlame;

typedef struct ActorList {
    MobyFlame *first;               /* 0x00 */
} ActorList;

typedef struct ActorBlock {
    struct ActorBlock *next;        /* 0x00 */
    char pad_04[0x8];
    ActorList *actors;              /* 0x0C */
} ActorBlock;

typedef struct ACTOR_Troupe {
    char pad_00[0x8];
    ActorBlock *blocks;             /* 0x08 */
    char pad_0C[0x8];
} ACTOR_Troupe;

extern ACTOR_Troupe D_L01_003B3080;
typedef struct FrameCount {
    unsigned int value;             /* 0x00 */
} FrameCount;

extern FrameCount g_frameCount;
extern char _vt$9MobyFlame[];

extern int MobyFlame_CanBurn__FP4Moby(struct Moby *moby);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(struct Moby *moby, VEC3 *out, int predict, int useBone);
extern void FIRECRACKER_Emit__F28FIRECRACKER_NoSmokeBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void *ACTOR_Emit__FPiP12ACTOR_Troupei(int *ok, ACTOR_Troupe *troupe, int count);
extern void Spawn__9MobyFlameP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthPC15MobyFlameEffect(MobyFlame *self, struct Moby *moby, const MobyFlameConfig *config, float damage, unsigned int flags, struct PLAYER *player, int strength, const MobyFlameEffect *effect);

static __inline__ void SetConfig(MobyFlame *self, const MobyFlameConfig *config)
{
    self->unk_24 = config->unk_00;
    self->unk_34 = config->unk_04;
}

static __inline__ MobyFlame *Construct(MobyFlame *self)
{
    if (self != 0) {
        self->unk_00 = 0;
        self->unk_04 = 0;
        self->vtbl = _vt$9MobyFlame;
        self->unk_24 = 0;
    }
    return self;
}

void MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(struct Moby *moby, const MobyFlameConfig *config, float damage, unsigned int flags, struct PLAYER *player, int strength, int refresh, const MobyFlameEffect *effect, const VEC3 *pos)
{
    VEC3 target;

    if (!MobyFlame_CanBurn__FP4Moby(moby))
        return;

    if (refresh) {
        ActorBlock *block;
        MobyFlame *flame;

        for (block = D_L01_003B3080.blocks; block != 0; block = block->next) {
            for (flame = block->actors->first; flame != 0; flame = flame->next) {
                if (flame->moby == moby) {
                    SetConfig(flame, config);
                    if (flame->effectFrame + 8 <= g_frameCount.value) {
                        flame->effectFrame = g_frameCount.value;
                        if (pos == 0) {
                            MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(moby, &target, 1, 0);
                            pos = &target;
                        }
                        if (effect->firecracker != -1)
                            FIRECRACKER_Emit__F28FIRECRACKER_NoSmokeBuiltinIDPC4VEC3(effect->firecracker, pos);
                    }
                    return;
                }
            }
        }
    }
    {
        int ok = 0;
        MobyFlame *flame = ACTOR_Emit__FPiP12ACTOR_Troupei(&ok, &D_L01_003B3080, 1);

        if (ok) {
            flame = Construct(flame);
            Spawn__9MobyFlameP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthPC15MobyFlameEffect(flame, moby, config, damage, flags, player, strength, effect);
            if (flame->effectFrame + 8 <= g_frameCount.value) {
                flame->effectFrame = g_frameCount.value;
                if (pos == 0) {
                    MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(moby, &target, 1, 0);
                    pos = &target;
                }
                if (effect->firecracker != -1)
                    FIRECRACKER_Emit__F28FIRECRACKER_NoSmokeBuiltinIDPC4VEC3(effect->firecracker, pos);
            }
        }
    }
}
