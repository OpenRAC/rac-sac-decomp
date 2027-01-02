/* Lvl02BotHelp_Update__FP4Mobyf -- 1588 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Watches what the player does with the gadget bots and shows the tutorial text
 * for each step that is taking too long.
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

extern unsigned char D_L04_0028A7C0;    /* panel smashed */
extern unsigned char D_L04_0028A7C1;    /* bot electrified */
extern unsigned char D_L04_0028A7C2;    /* wires powered */
extern unsigned char D_L04_0028A7C3;    /* stack switch used */
extern unsigned char D_L04_0028A7C4;    /* stack area reached */
extern const char D_L04_002C8BF8[];     /* "ht_tokyobots_gbprime" */
extern const char D_L04_002C8C10[];     /* "ht_tokyobots_attack" */
extern const char D_L04_002C8C28[];     /* "ht_tokyobots_smash_panel" */
extern const char D_L04_002C8C48[];     /* "ht_tokyobots_charge2" */
extern const char D_L04_002C8C60[];     /* "ht_tokyobots_wires" */
extern const char D_L04_002C8C78[];     /* "ht_tokyobots_stacking3" */
extern const char D_L04_002C8C90[];     /* "ht_expect_talk" */
extern const char D_L04_002C8CA0[];     /* "ht_tokyobots_ties" */
extern const char D_L04_002C8CB8[];     /* "ht_foundrybots_switch_bots" */

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int Lvl02Controller_GetActiveSegment__Fv(void);
extern int GadgetBotController_GetActiveChallengeId__Fv(void);
extern int GadgetBotWidgetShared_IsActive__FP4Moby(Moby *widget);
extern Moby *GadgetBot_GetPlayer__Fv(void);
extern int GadgetBot_IsElectrified__FP4Moby(Moby *bot);
extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const Trigger *trigger);
extern VEC3 *GAMETARGET_GetTargetPos__Fv(void);

#define FRAME_TIME (1.0f / 25.0f)

static __inline__ float DistanceSqXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

#define SHOW_HELP(text, id, once)                                       \
    do {                                                                \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, once, 0);    \
    } while (0)

#define REPEAT_HELP(text, id)                                           \
    do {                                                                \
        HUDHELP_ForgetHelpWasShown__Fi(id);                             \
        SHOW_HELP(text, id, 1);                                         \
    } while (0)

void Lvl02BotHelp_Update__FP4Mobyf(Moby *self, float dt)
{
    BotHelpParams *params = self->params;
    BotHelpState *state = self->state;
    int challenge;
    unsigned int i;

    if (Lvl02Controller_GetActiveSegment__Fv() == 1) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }

    if (self->phase == 10) {
        if (!HUDHELP_WasShown__Fi(-0x71))
            SHOW_HELP(D_L04_002C8BF8, -0x71, 1);
        self->phase = 11;
    } else if (self->phase < 10) {
        self->phase++;
    }

    challenge = GadgetBotController_GetActiveChallengeId__Fv();

    if (!HUDHELP_WasShown__Fi(-0x72)
        && GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->attackArea.trigger)
        && challenge == 0)
        SHOW_HELP(D_L04_002C8C10, -0x72, 1);

    if (!D_L04_0028A7C0 && challenge == 0) {
        float distSq;

        if (GadgetBotWidgetShared_IsActive__FP4Moby(params->panel.moby))
            D_L04_0028A7C0 = 1;
        distSq = DistanceSqXZ(GAMETARGET_GetTargetPos__Fv(), &params->panel.moby->pos);
        if (state->nearPanel) {
            if (distSq >= 9.0f)
                state->nearPanel = 0;
        } else if (distSq <= 2.25f) {
            state->panelVisits++;
            if (state->panelVisits >= 3) {
                REPEAT_HELP(D_L04_002C8C28, -0x74);
                state->panelVisits = 0;
            }
            state->nearPanel = 1;
        }
    }

    if (GadgetBot_GetPlayer__Fv() != 0) {
        if (GadgetBot_IsElectrified__FP4Moby(GadgetBot_GetPlayer__Fv()))
            D_L04_0028A7C1 = 1;
    }
    if (!D_L04_0028A7C1) {
        if (state->nearCharger) {
            state->chargeTime += FRAME_TIME;
            if (state->chargeTime >= 30.0f) {
                REPEAT_HELP(D_L04_002C8C48, -0x75);
                state->chargeTime = 0.0f;
            }
        } else if (DistanceSqXZ(GAMETARGET_GetTargetPos__Fv(), &params->charger.moby->pos) <= 81.0f) {
            state->nearCharger = 1;
        }
    }

    if (!D_L04_0028A7C2 && D_L04_0028A7C1 && challenge == 0) {
        if (GadgetBotWidgetShared_IsActive__FP4Moby(params->wires.moby))
            D_L04_0028A7C2 = 1;
        state->wiresTime += FRAME_TIME;
        if (state->wiresTime >= 30.0f) {
            REPEAT_HELP(D_L04_002C8C60, -0x76);
            state->wiresTime = 0.0f;
        }
    }

    if (!D_L04_0028A7C3 && challenge == 0) {
        if (GadgetBotWidgetShared_IsActive__FP4Moby(params->stack.moby))
            D_L04_0028A7C3 = 1;
        if (D_L04_0028A7C4) {
            state->stackTime += FRAME_TIME;
            if (state->stackTime >= 30.0f) {
                REPEAT_HELP(D_L04_002C8C78, -0x78);
                state->stackTime = 0.0f;
            }
        } else if (GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->stackArea.trigger)) {
            D_L04_0028A7C4 = 1;
        }
    }

    if (challenge == 0) {
        if (state->inTieArea) {
            if (!GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->tieArea.trigger))
                state->inTieArea = 0;
            SHOW_HELP(D_L04_002C8C90, -0x171, 0);
            state->tieTime += FRAME_TIME;
            if (state->tieTime >= 90.0f) {
                REPEAT_HELP(D_L04_002C8CA0, -0x79);
                state->tieTime = 0.0f;
            }
        } else {
            state->tieTime = 0.0f;
            if (GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->tieArea.trigger)) {
                state->inTieArea = 1;
                state->tieVisits++;
                if (state->tieVisits >= 3) {
                    REPEAT_HELP(D_L04_002C8CA0, -0x79);
                    state->tieVisits = 0;
                }
            }
        }
    }

    if (state->showSwitch) {
        if (state->player == 0) {
            for (i = 0; i < 3; i++) {
                if ((params->switches[i].moby->flags & 1)
                    && GadgetBotWidgetShared_IsActive__FP4Moby(params->switches[i].moby)) {
                    SHOW_HELP(D_L04_002C8CB8, -0x7A, 1);
                    state->player = GadgetBot_GetPlayer__Fv();
                    state->switchTime = 0.0f;
                    break;
                }
            }
        } else {
            if (state->player != GadgetBot_GetPlayer__Fv())
                state->showSwitch = 0;
            state->switchTime += FRAME_TIME;
            if (state->switchTime >= 30.0f) {
                REPEAT_HELP(D_L04_002C8CB8, -0x7A);
                state->switchTime = 0.0f;
            }
        }
    }
}
