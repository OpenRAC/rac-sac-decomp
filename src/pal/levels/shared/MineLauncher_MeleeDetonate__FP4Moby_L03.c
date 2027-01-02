/* MineLauncher_MeleeDetonate__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Uses up one mine of the launcher after a melee hit, forgets the loaded mine
 * and starts the cooldown of 75 updates.
 */

typedef struct GadgetData {
    char pad_00[0x60];
    int ammo;                       /* 0x60 */
} GadgetData;

typedef struct LauncherState {
    char pad_00[0x4];
    struct Moby *mine;              /* 0x04 */
    char pad_08[0x34];
    int cooldown;                   /* 0x3C */
} LauncherState;

typedef struct Moby {
    char pad_00[0x58];
    LauncherState *state;           /* 0x58 */
} Moby;

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);

void MineLauncher_MeleeDetonate__FP4Moby(Moby *moby)
{
    LauncherState *state = moby->state;

    GADGET_GetData__FUi(9)->ammo--;
    state->cooldown = 75;
    state->mine = 0;
}
