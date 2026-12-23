/* MOBY_GetExpValue__FPC4Moby -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the experience for killing a moby: from the handler of its type, or
 * a share of the level total that drops to a quarter after repeated kills. The
 * stealth multiplier applies while the first gadget slot is in state 1.
 */

typedef struct Moby Moby;

typedef struct MobyClass {
    char pad_00[0x34];
    int hasReward;                  /* 0x34 */
    char pad_38[0x1C];
    int (*getExp)(const Moby *self); /* 0x54 */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *info;                /* 0x10 */
    char pad_14[0x3C];
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x18];
    unsigned int spawnId;           /* 0x5C */
};

typedef struct Scene {
    char pad_00[0x34];
    MobyType *types;                /* 0x34 */
} Scene;

typedef struct BoltBase {
    float fraction;                 /* 0x00 */
    float expFraction;              /* 0x04 */
} BoltBase;

typedef struct RewardInfo {
    char pad_00[0xC];
    int count;                      /* 0x0C */
} RewardInfo;

typedef struct GadgetState {
    char pad_00[0x44];
    int field_44;                   /* 0x44 */
} GadgetState;

typedef struct PLAYER {
    char pad_00[0x574];
    GadgetState *gadgets;           /* 0x574 */
} PLAYER;

extern Scene *G_UberBOG;
extern unsigned char *D_L01_00254FC4;
extern BoltBase *D_L01_00254FC0;
extern PLAYER *g_pActivePlayer;

extern RewardInfo *MOBY_GetRewardInfo__FPC4Moby(const Moby *self);
extern unsigned int LEVEL_GetExperienceTotal__Fv(void);
extern int MOBY_GetDeathCount__FPC4MobyPUi(const Moby *self, unsigned int *index);
extern unsigned int MOBY_GetMobyTypeSpawnedDeathCount__FPC8MobyType(const MobyType *type);
extern int CLANKSTEALTH_UseStealthMultiplier__FiPC4Moby(int value, const Moby *moby);

static __inline__ BoltBase *GetBoltBase(const Moby *moby)
{
    return &D_L01_00254FC0[D_L01_00254FC4[moby->type - G_UberBOG->types]];
}

static __inline__ int IsInState(const GadgetState *gadget, int state)
{
    return gadget->field_44 == state;
}

int MOBY_GetExpValue__FPC4Moby(const Moby *self)
{
    MobyClass *info = self->type->info;
    int value = 0;

    if (info->getExp != 0) {
        value = info->getExp(self);
    } else if (info->hasReward != 0) {
        RewardInfo *reward = MOBY_GetRewardInfo__FPC4Moby(self);
        BoltBase *base;
        float exp;
        int isFresh;

        if (reward == 0) {
            return 0;
        }
        base = GetBoltBase(self);
        exp = LEVEL_GetExperienceTotal__Fv() * base->expFraction;
        if (self->spawnId != 0) {
            isFresh = (unsigned char)MOBY_GetDeathCount__FPC4MobyPUi(self, 0) < 2;
        } else {
            isFresh = MOBY_GetMobyTypeSpawnedDeathCount__FPC8MobyType(self->type) < reward->count * 2;
        }
        if (!isFresh) {
            exp *= 0.25f;
        }
        value = (int)exp;
    }
    if (IsInState(g_pActivePlayer->gadgets, 1)) {
        value = CLANKSTEALTH_UseStealthMultiplier__FiPC4Moby(value, self);
    }
    return value;
}
