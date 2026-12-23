/* Lvl07BotHelp_Init__FP4Moby -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the gadgetbot hints of the level: resolves their links and starts their
 * timers. The hints are not needed once level 21 is open.
 */

typedef struct MobyLink {
    struct Moby *moby;
} MobyLink;

typedef struct TriggerLink {
    struct Trigger *trigger;
} TriggerLink;

typedef struct Params {
    MobyLink widget_00;                     /* 0x00 */
    TriggerLink trigger_04;                 /* 0x04 */
    MobyLink moby_08;                       /* 0x08 */
    TriggerLink trigger_0C;                 /* 0x0C */
    TriggerLink trigger_10;                 /* 0x10 */
    MobyLink widget_14;                     /* 0x14 */
    TriggerLink trigger_18;                 /* 0x18 */
} Params;

/* Countdown or elapsed time of the three timed hints, in seconds. */
typedef struct State {
    float biteTimer;                        /* 0x00 */
    float needThreeTimer;                   /* 0x04 */
    float switchTimer;                      /* 0x08 */
} State;

typedef struct Moby {
    char pad_00[0x54];
    struct Params *params;                  /* 0x54 */
    struct State *state;                    /* 0x58 */
} Moby;

extern int GLOBALVARS_CanGoToLevel__FUi(unsigned int level);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);

int Lvl07BotHelp_Init__FP4Moby(Moby *self)
{
    Params *params = self->params;
    State *state = self->state;

    if (GLOBALVARS_CanGoToLevel__FUi(21)) {
        return -1;
    }
    MOBY_InitMobyLink__FP8MobyLinkb(&params->widget_00, 0);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_04);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_08, 0);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_0C);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_10);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->widget_14, 0);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_18);
    state->biteTimer = 15.0f;
    state->needThreeTimer = 0.0f;
    state->switchTimer = 1000.0f;
    return 1;
}
