/* SkyscrapersHelpManager_Init__FP4Moby -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of the help manager and notes whether its help text still
 * has to be shown. Fails when a link is missing.
 */

struct Moby;
typedef struct MobyLink { struct Moby *moby; } MobyLink;
typedef struct TriggerLink { int trigger; } TriggerLink;

typedef struct HelpParams {
    MobyLink mobys[2];          /* 0x00 */
    TriggerLink triggers[4];    /* 0x08 */
} HelpParams;

typedef struct HelpState { int step; } HelpState;

typedef struct Moby {
    char pad_00[0x54];
    HelpParams *params;         /* 0x54 */
    HelpState *state;           /* 0x58 */
} Moby;

extern unsigned char D_L04_0028AEAC;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern int HUDHELP_WasShown__Fi(int message);

int SkyscrapersHelpManager_Init__FP4Moby(Moby *moby)
{
    HelpParams *params = moby->params;
    HelpState *state = moby->state;

    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->mobys[0], 0))
        return 0;
    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->mobys[1], 0))
        return 0;
    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->triggers[0]))
        return 0;
    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->triggers[1]))
        return 0;
    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->triggers[2]))
        return 0;
    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->triggers[3]))
        return 0;

    state->step = 0;
    D_L04_0028AEAC = HUDHELP_WasShown__Fi(-192) ^ 1;
    return 1;
}
