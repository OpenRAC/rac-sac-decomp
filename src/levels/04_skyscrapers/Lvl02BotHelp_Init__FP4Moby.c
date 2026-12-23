/* Lvl02BotHelp_Init__FP4Moby -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the objects and areas the bot tutorial watches and clears its timers.
 * The tutorial is not kept once level 5 can be visited.
 */

typedef struct Trigger Trigger;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xA];
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct TriggerLink {
    Trigger *trigger;               /* 0x00 */
} TriggerLink;

typedef struct BotHelpParams {
    MobyLink panel;                 /* 0x00 */
    MobyLink charger;               /* 0x04 */
    MobyLink wires;                 /* 0x08 */
    TriggerLink stackArea;          /* 0x0C */
    MobyLink stack;                 /* 0x10 */
    TriggerLink tieArea;            /* 0x14 */
    MobyLink unk_18;                /* 0x18 */
    TriggerLink attackArea;         /* 0x1C */
    MobyLink switches[3];           /* 0x20 */
} BotHelpParams;

typedef struct BotHelpState {
    float chargeTime;               /* 0x00 */
    float wiresTime;                /* 0x04 */
    float stackTime;                /* 0x08 */
    float tieTime;                  /* 0x0C */
    float switchTime;               /* 0x10 */
    Moby *player;                   /* 0x14 */
    unsigned char nearPanel;        /* 0x18 */
    unsigned char panelVisits;      /* 0x19 */
    unsigned char nearCharger;      /* 0x1A */
    unsigned char tieVisits;        /* 0x1B */
    unsigned char inTieArea;        /* 0x1C */
    unsigned char showSwitch;       /* 0x1D */
} BotHelpState;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern int GLOBALVARS_CanGoToLevel__FUi(unsigned int level);
extern int HUDHELP_WasShown__Fi(int id);

int Lvl02BotHelp_Init__FP4Moby(Moby *self)
{
    BotHelpParams *params = self->params;
    BotHelpState *state = self->state;
    MobyLink *link;
    unsigned int i;

    MOBY_InitMobyLink__FP8MobyLinkb(&params->panel, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->charger, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->wires, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->stack, 0);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->stackArea);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->tieArea);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_18, 0);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->attackArea);
    for (i = 0, link = params->switches; i < 3; i++, link++) {
        if (!MOBY_InitMobyLink__FP8MobyLinkb(link, 0))
            return 0;
    }

    self->phase = 0;
    state->nearPanel = 0;
    state->panelVisits = 0;
    state->nearCharger = 0;
    state->inTieArea = 0;
    state->tieVisits = 0;
    state->chargeTime = 0.0f;
    state->wiresTime = 0.0f;
    state->stackTime = 0.0f;
    state->tieTime = 0.0f;
    state->switchTime = 0.0f;
    state->player = 0;
    state->showSwitch = HUDHELP_WasShown__Fi(-0x7A) ^ 1;
    if (GLOBALVARS_CanGoToLevel__FUi(5))
        return -1;
    return 1;
}
