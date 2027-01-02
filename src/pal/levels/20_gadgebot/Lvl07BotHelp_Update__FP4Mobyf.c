/* Lvl07BotHelp_Update__FP4Mobyf -- 780 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shows the gadgetbot hints of the level when the player reaches their triggers or
 * takes too long, and removes itself while a challenge is running.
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
    char pad_00[0x30];
    float pos[4];                           /* 0x30 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    Params *params;                         /* 0x54 */
    State *state;                           /* 0x58 */
    char pad_5C[8];
    unsigned char flags;                    /* 0x64 */
    char pad_65[0x1B];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                            /* 0x0C */
    char pad_10[0x2C];
    unsigned int numMobys;                  /* 0x3C */
} MobyType;

/* What the player has already done. */
extern unsigned char D_L20_00206C69;
extern unsigned char D_L20_00206C6A;
extern unsigned char D_L20_00206C6B;
extern unsigned char D_L20_00206C6C;
extern unsigned char D_L20_00206C6D;

extern const char D_L20_0023CE68[];         /* "ht_tokyobots_bite_switch" */
extern const char D_L20_0023CE88[];         /* "ht_foundrybots_magne" */
extern const char D_L20_0023CEA0[];         /* "ht_foundrybots_need_three" */
extern const char D_L20_0023CEC0[];         /* "ht_foundrybots_switch_bots" */

extern int GadgetBotController_GetActiveChallengeId__Fv(void);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int GadgetBotWidgetShared_IsActive__FP4Moby(Moby *widget);
extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const struct Trigger *trigger);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct Trigger *trigger, const void *point);
extern MobyType *GadgetBot_GetType__Fv(void);
extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

/* Shows one of the hints. */
#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0); \
    } while (0)

void Lvl07BotHelp_Update__FP4Mobyf(Moby *self, float dt)
{
    Params *params = self->params;
    State *state = self->state;

    if (GadgetBotController_GetActiveChallengeId__Fv()) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }
    if (!D_L20_00206C69) {
        if (GadgetBotWidgetShared_IsActive__FP4Moby(params->widget_00.moby)) {
            D_L20_00206C69 = 1;
        }
        if (!D_L20_00206C6A) {
            if (GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger_04.trigger)) {
                D_L20_00206C6A = 1;
            }
        }
        if (D_L20_00206C6A) {
            state->biteTimer -= 1.0f / 25.0f;
            if (state->biteTimer <= 0.0f) {
                HUDHELP_ForgetHelpWasShown__Fi(-0x7B);
                SHOW_HELP(D_L20_0023CE68, -0x7B);
                state->biteTimer = 60.0f;
            }
        }
    }
    if (!HUDHELP_WasShown__Fi(-0x6E) && params->moby_08.moby->mode == 1) {
        SHOW_HELP(D_L20_0023CE88, -0x6E);
    }
    if (!D_L20_00206C6B) {
        if (GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger_0C.trigger)) {
            unsigned int count = 0;
            unsigned int i;

            for (i = 0; i < GadgetBot_GetType__Fv()->numMobys; i++) {
                Moby *bot = &GadgetBot_GetType__Fv()->mobys[i];

                if (bot->flags & 1) {
                    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger_0C.trigger, bot->pos)) {
                        count++;
                    }
                }
            }
            if (count < 3) {
                state->needThreeTimer += 1.0f / 25.0f;
                if (state->needThreeTimer >= 20.0f) {
                    HUDHELP_ForgetHelpWasShown__Fi(-0x7C);
                    SHOW_HELP(D_L20_0023CEA0, -0x7C);
                    state->needThreeTimer = 0.0f;
                }
            }
        }
        if (GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger_10.trigger)) {
            D_L20_00206C6B = 1;
        }
    }
    if (!D_L20_00206C6D) {
        if (D_L20_00206C6C) {
            state->switchTimer += 1.0f / 25.0f;
            if (state->switchTimer >= 60.0f) {
                HUDHELP_ForgetHelpWasShown__Fi(-0x7A);
                SHOW_HELP(D_L20_0023CEC0, -0x7A);
                state->switchTimer = 0.0f;
            }
        } else if (GadgetBotWidgetShared_IsActive__FP4Moby(params->widget_14.moby)) {
            D_L20_00206C6C = 1;
        }
        if (GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger_18.trigger)) {
            D_L20_00206C6D = 1;
        }
    }
}
