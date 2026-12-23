/* lvl07HelpTextManager_Init__FP4Moby -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the manager's trigger and moby links, makes two help messages available
 * again and arms the skill points that have not been earned yet.
 */

typedef struct TriggerLink {
    void *trigger;
} TriggerLink;

typedef struct MobyLink {
    struct Moby *moby;
} MobyLink;

typedef struct HelpTextParams {
    TriggerLink tangleTrigger;      /* 0x00 */
    MobyLink tangleMobys[3];        /* 0x04 */
    TriggerLink trigger_10;         /* 0x10 */
    TriggerLink trigger_14;         /* 0x14 */
    MobyLink gearsMoby;             /* 0x18 */
    TriggerLink gearsTrigger;       /* 0x1C */
    TriggerLink trigger_20;         /* 0x20 */
    TriggerLink trigger_24;         /* 0x24 */
} HelpTextParams;

typedef struct HelpTextState {
    unsigned char skillPointFailed; /* 0x00 */
} HelpTextState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    HelpTextParams *params;         /* 0x54 */
    HelpTextState *state;           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

extern unsigned char g_moby_firstInit;
extern unsigned char g_skillPointTempData[];

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);

int lvl07HelpTextManager_Init__FP4Moby(Moby *self)
{
    HelpTextParams *params = self->params;
    HelpTextState *state = self->state;

    MOBY_InitTriggerLink__FP11TriggerLink(&params->tangleTrigger);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_10);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_14);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->tangleMobys[0], 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->tangleMobys[1], 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->tangleMobys[2], 0);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->gearsTrigger);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->gearsMoby, 0);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_20);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_24);
    HUDHELP_ForgetHelpWasShown__Fi(-62);
    if (g_moby_firstInit) {
        HUDHELP_ForgetHelpWasShown__Fi(-58);
        state->skillPointFailed = 0;
    }
    if (!GLOBAL_GetFlagBit__FUiUc(0x1C, 7)) {
        g_skillPointTempData[0xC] = 1;
        g_skillPointTempData[8] = 0;
    }
    if (!state->skillPointFailed && !GLOBAL_GetFlagBit__FUiUc(0x1D, 0)) {
        g_skillPointTempData[0xD] = 1;
        g_skillPointTempData[9] = 0;
    }
    self->timer = 20.0f;
    return 1;
}
