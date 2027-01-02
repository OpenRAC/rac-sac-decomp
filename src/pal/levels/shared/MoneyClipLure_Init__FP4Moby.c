/* MoneyClipLure_Init__FP4Moby -- 204 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Prepares a thrown money clip: no targets yet, a random glow phase, and the
 * mover and joint callback it is animated with.
 */

typedef struct MoverMoby { char pad_00[0x70]; } MoverMoby;
typedef struct MoverMobyConfig MoverMobyConfig;

typedef struct IntRef { int value; } IntRef;

typedef struct TargetList {
    void *entries[16];                      /* 0x00 */
    int count;                              /* 0x40 */
} TargetList;

typedef struct MoneyClipLure_State {
    TargetList targets;                     /* 0x00 */
    char pad_44[0x18];
    float glow;                             /* 0x5C */
    int unk_60;                             /* 0x60 */
    float unk_64;                           /* 0x64 */
    MoverMoby mover;                        /* 0x68 */
    int sound;                              /* 0xD8 */
    unsigned char unk_DC;                   /* 0xDC */
} MoneyClipLure_State;

struct Moby;

typedef struct AnimSub {
    char pad_00[0xB4];
    void (*modifyJoints)(struct Moby *);    /* 0xB4 */
} AnimSub;

typedef struct Moby {
    char pad_00[0x48];
    AnimSub *sub;                           /* 0x48 */
    char pad_4C[0x0C];
    MoneyClipLure_State *state;             /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

extern IntRef G_invalidSoundHandle;
extern const MoverMobyConfig G_moverMoby_defaultStaticMoverConfig;

extern int rand(void);
extern void MOVERMOBY_Init__FP4MobyP9MoverMobyPC15MoverMobyConfig(Moby *moby, MoverMoby *mover, const MoverMobyConfig *config);
extern void MoneyClipLure_ModifyJointsCallback__FP4Moby(Moby *moby);

static __inline__ void ClearTargets(TargetList *list)
{
    unsigned int i;

    for (i = 0; i < 16; i++)
        list->entries[i] = 0;
    list->count = 0;
}

int MoneyClipLure_Init__FP4Moby(Moby *moby)
{
    MoneyClipLure_State *state = moby->state;

    moby->timer = 750.0f;
    ClearTargets(&state->targets);
    state->sound = G_invalidSoundHandle.value;
    state->unk_60 = 0;
    state->glow = rand() * (1.0f / 2147483648.0f);
    state->unk_64 = 0.4f;
    state->unk_DC = 0;
    MOVERMOBY_Init__FP4MobyP9MoverMobyPC15MoverMobyConfig(moby, &state->mover, &G_moverMoby_defaultStaticMoverConfig);
    moby->sub->modifyJoints = MoneyClipLure_ModifyJointsCallback__FP4Moby;
    return 1;
}
