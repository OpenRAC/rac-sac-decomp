/* FoamMissileLauncher_Init__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Links the launcher's trigger, sets its reload timer and clears its missile slots.
 */

typedef struct TriggerLink {
    int trigger; /* 0x00 */
} TriggerLink;

struct Moby;

typedef struct LauncherState {
    struct Moby *missiles[3]; /* 0x00 */
} LauncherState;

typedef struct Moby {
    char pad_00[0x54];
    TriggerLink *params;  /* 0x54 */
    LauncherState *state; /* 0x58 */
    char pad_5C[0x14];
    float timer; /* 0x70 */
} Moby;

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);

int FoamMissileLauncher_Init__FP4Moby(Moby *moby)
{
    LauncherState *state = moby->state;
    unsigned int i;

    if (!MOBY_InitTriggerLink__FP11TriggerLink(moby->params)) {
        return 0;
    }
    moby->timer = 5.0f;
    for (i = 0; i < 3; i++) {
        state->missiles[i] = 0;
    }
    return 1;
}
