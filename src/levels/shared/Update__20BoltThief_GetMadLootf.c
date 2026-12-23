/* Update__20BoltThief_GetMadLootf -- 500 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the bolt thief to the loot, then plays the start, the loop and the end
 * of the suction, pulling bolts along both beams while the loop lasts.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MobyType MobyType;

typedef struct Navigate {
    char pad_00[0x48];
    float field_48;                 /* 0x48 */
    char pad_4C[0x14];
    float boltRadius;               /* 0x60 */
} Navigate;

typedef struct BoltThiefState {
    char pad_00[0xC4];
    int field_C4;                   /* 0xC4 */
} BoltThiefState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    Navigate *params;               /* 0x54 */
    BoltThiefState *state;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

/* What the state keeps while it runs: the ends of the two suction beams. */
typedef struct LootData {
    VEC3 leftNozzle;                /* 0x00 */
    VEC3 rightNozzle;               /* 0x0C */
    VEC3 leftReach;                 /* 0x18 */
    VEC3 rightReach;                /* 0x24 */
    float timer;                    /* 0x30 */
    unsigned char done;             /* 0x34 */
} LootData;

typedef struct StateMachine {
    char pad_00[0xC];
    LootData *data;                 /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct LootState {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} LootState;

typedef struct NavigateParams NavigateParams;

extern const NavigateParams D_L16_002B7800[];
extern float G_yClampDist;
extern unsigned int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(
    Navigate *navigate, Moby *moby, const NavigateParams *params, unsigned int flags, float yClamp);
extern void BoltThief_Moved__FP4Moby(Moby *moby);
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC3 *pos, float radius, unsigned int flags);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);
extern int BOLTACTOR_AreBoltsInSphere__FPC4VEC3f(const VEC3 *center, float radiusSquared);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);
extern void BoltThief_GiveMeBolts__FP4MobyUi(Moby *moby, unsigned int count);
extern void BOLTACTOR_RegisterBoltMagnet__FPC4VEC3fT0PFP4MobyUi_vP4Moby(
    const VEC3 *start, float radiusSquared, const VEC3 *end,
    void (*collect)(Moby *moby, unsigned int count), Moby *moby);

void Update__20BoltThief_GetMadLootf(LootState *self, float dt)
{
    Moby *moby = self->machine->moby;
    LootData *loot = self->machine->data;
    Navigate *navigate = moby->params;

    switch (MOBY_GetMobyAnim__FPC4Moby(moby)) {
    case 8: {
        int walking = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(
            navigate, moby, D_L16_002B7800, 0, G_yClampDist);

        BoltThief_Moved__FP4Moby(moby);
        GU_DamageBreakables__FPC4VEC3fUi(&moby->pos, 0.75f, 0);
        GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.2f, 0, 1);
        if (!walking || BOLTACTOR_AreBoltsInSphere__FPC4VEC3f(
                            &moby->pos, navigate->boltRadius * navigate->boltRadius))
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 4, 0.125f, 0, 1, 0.0f);
        break;
    }
    case 4:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 5, 0.125f, 0, 1, 0.0f);
        break;
    case 5:
        moby->state->field_C4 = 2;
        BOLTACTOR_RegisterBoltMagnet__FPC4VEC3fT0PFP4MobyUi_vP4Moby(
            &loot->rightNozzle, navigate->boltRadius * navigate->boltRadius, &loot->rightReach,
            BoltThief_GiveMeBolts__FP4MobyUi, moby);
        BOLTACTOR_RegisterBoltMagnet__FPC4VEC3fT0PFP4MobyUi_vP4Moby(
            &loot->leftNozzle, navigate->boltRadius * navigate->boltRadius, &loot->leftReach,
            BoltThief_GiveMeBolts__FP4MobyUi, moby);
        loot->timer -= dt;
        if (loot->timer <= 0.0f)
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 6, 0.125f, 0, 1, 0.0f);
        break;
    case 6:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            loot->done = 1;
        break;
    }
}
