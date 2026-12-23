/* Arena4Controller_Init__FP4Moby -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the shower arena and its movies, and checks that every object the
 * arena needs is linked.
 */

typedef struct ControllerParams {
    void *unk_00;                   /* 0x00 */
    char pad_04[0x3C];
    void *unk_40[6];                /* 0x40 */
    void *unk_58;                   /* 0x58 */
    void *unk_5C;                   /* 0x5C */
    char pad_60[0x8];
    void *unk_68;                   /* 0x68 */
} ControllerParams;

typedef struct ControllerState {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
} ControllerState;

typedef struct Moby {
    char pad_00[0x54];
    ControllerParams *params;       /* 0x54 */
    ControllerState *state;         /* 0x58 */
} Moby;

extern struct {
    Moby *moby;
} pA4Controller_pMoby;
extern char g_skillPointTempData[];

extern void Arena_Init__FP4Moby(Moby *moby);
extern void Arena_SetLevelToLoad__FUi(unsigned int level);
extern void Arena_SetEnterMovie__FUi(unsigned int movie);
extern void Arena_SetExitMovie__FUi(unsigned int movie);

int Arena4Controller_Init__FP4Moby(Moby *self)
{
    ControllerState *state;
    ControllerParams *params;
    int i;

    pA4Controller_pMoby.moby = self;
    state = self->state;
    params = self->params;
    state->unk_00 = 0;
    state->unk_04 = 0;
    Arena_Init__FP4Moby(self);
    Arena_SetLevelToLoad__FUi(22);
    Arena_SetEnterMovie__FUi(3);
    Arena_SetExitMovie__FUi(15);
    for (i = 0; i < 6; i++) {
        if (params->unk_40[i] == 0)
            return 0;
    }
    if (params->unk_58 == 0)
        return 0;
    if (params->unk_5C == 0)
        return 0;
    if (params->unk_00 == 0 || params->unk_68 == 0)
        return 0;
    state->unk_0C = 0;
    state->unk_10 = 0;
    g_skillPointTempData[12] = 0;
    g_skillPointTempData[13] = 0;
    return 1;
}
