/* DamRaceHelpManager_Init__FP4Moby -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of the help manager and forgets that its first help was shown.
 */

typedef struct MobyLink {
    struct Moby *moby;              /* 0x00 */
} MobyLink;

typedef struct TriggerLink {
    int trigger;                    /* 0x00 */
} TriggerLink;

typedef struct DamRaceHelpManagerParams {
    MobyLink link_00;           /* 0x00 */
    TriggerLink link_04;        /* 0x04 */
    MobyLink link_08;           /* 0x08 */
    TriggerLink link_0C;        /* 0x0C */
    MobyLink link_10;           /* 0x10 */
    MobyLink link_14;           /* 0x14 */
    TriggerLink link_18;        /* 0x18 */
    MobyLink link_1C;           /* 0x1C */
    TriggerLink link_20;        /* 0x20 */
} DamRaceHelpManagerParams;

typedef struct Moby {
    char pad_00[0x54];
    DamRaceHelpManagerParams *params; /* 0x54 */
} Moby;

extern int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);
extern int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);

int DamRaceHelpManager_Init__FP4Moby(Moby *self)
{
    DamRaceHelpManagerParams *params = self->params;

    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->link_00, 0)) {
        return 0;
    }
    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->link_04)) {
        return 0;
    }
    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->link_08, 0)) {
        return 0;
    }
    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->link_0C)) {
        return 0;
    }
    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->link_10, 0)) {
        return 0;
    }
    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->link_14, 0)) {
        return 0;
    }
    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->link_18)) {
        return 0;
    }
    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->link_1C, 0)) {
        return 0;
    }
    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->link_20)) {
        return 0;
    }
    HUDHELP_ForgetHelpWasShown__Fi(-401);
    return 1;
}
