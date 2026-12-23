/* OperaAlienMedium_Spawn__FP7MATRIX4P22OperaSharedExposedData -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a medium opera alien at a matrix, unless all twelve enemy slots of its
 * controller are taken, and splashes goo around it.
 */

/* One enemy slot of the spawner. */
typedef struct EnemySlot {
    struct Moby *enemy;                     /* 0x00 */
    char pad_04[0x1C];
} EnemySlot;

typedef struct ControllerState {
    EnemySlot slots[12];                    /* 0x00 */
} ControllerState;

typedef struct Moby {
    char pad_00[0x58];
    ControllerState *state;                 /* 0x58 */
} Moby;

typedef struct NavigateConfig {
    int words[13];                          /* 0x00 */
} NavigateConfig;

typedef struct OperaSharedExposedData {
    NavigateConfig *navigate;               /* 0x00 */
    Moby *controller;                       /* 0x04 */
} OperaSharedExposedData;

typedef struct OperaAlienMediumParams {
    NavigateConfig navigate;                /* 0x00 */
    Moby *controller;                       /* 0x34 */
    int unk_38;                             /* 0x38 */
    int unk_3C;                             /* 0x3C */
    char pad_40[0x10];
} OperaAlienMediumParams;

extern struct MobyType *D_L18_00213FF8;
extern char D_L18_0024C7D0[];
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const struct MobyType *type, unsigned int uid, const struct MATRIX4 *mtx, unsigned int flags, void *data);
extern void GooSplash_Spawn__FP4MobyPC15GooSplashConfig(Moby *moby, const void *config);

/* Counts the occupied enemy slots of a controller. */
static __inline__ unsigned int CountEnemies(const Moby *controller)
{
    const ControllerState *state = controller->state;
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (state->slots[i].enemy != 0) {
            count++;
        }
    }
    return count;
}

void OperaAlienMedium_Spawn__FP7MATRIX4P22OperaSharedExposedData(struct MATRIX4 *mtx, OperaSharedExposedData *shared)
{
    OperaAlienMediumParams params;

    params.navigate = *shared->navigate;
    params.controller = shared->controller;
    params.unk_38 = 0;
    params.unk_3C = 0;
    if (CountEnemies(params.controller) != 12) {
        Moby *moby = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L18_00213FF8, 0xD6CDABFC, mtx, 1, &params);

        if (moby != 0) {
            GooSplash_Spawn__FP4MobyPC15GooSplashConfig(moby, D_L18_0024C7D0);
        }
    }
}
