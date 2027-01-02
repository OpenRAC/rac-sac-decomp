/* lvl07HelpTextManager_Update__FP4Mobyf -- 856 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shows the foundry's help messages as the player enters their triggers, repeats
 * the tanglevine one on a timer, and awards the level's two skill points.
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

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern unsigned char g_skillPointTempData[];
extern unsigned int D_L19_00278784;
extern unsigned int D_L19_00278788;
extern const char D_L19_002B6E88[]; /* "(-100)" */
extern const char D_L19_002B6E90[]; /* "ht_tanglevine_tangle_remind" */
extern const char D_L19_002B6EB0[]; /* "ht_foundry_gears" */
extern const char D_L19_002B6EC8[]; /* "(-58)" */
extern const char D_L19_002B6ED0[]; /* "(-62)" */
extern const char D_L19_002B6ED8[]; /* "(-63)" */
extern const char D_L19_002B6EE0[]; /* "(-60)" */

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);

/* Shows a help message the first time the player stands in the trigger. */
#define HELP_ON_ENTER(link, text, id)                                                   \
    do {                                                                                \
        if (!HUDHELP_WasShown__Fi(id) &&                                                \
            TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3((link).trigger, playerPos)) {  \
            HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0);                   \
        }                                                                               \
    } while (0)

void lvl07HelpTextManager_Update__FP4Mobyf(Moby *self, float dt)
{
    HelpTextParams *params = self->params;
    HelpTextState *state = self->state;
    VEC3 *playerPos = &g_pActivePlayer->pos;

    HELP_ON_ENTER(params->tangleTrigger, D_L19_002B6E88, -100);
    if (HUDHELP_WasShown__Fi(-100) && params->tangleMobys[0].moby->mode == 0 &&
        params->tangleMobys[1].moby->mode == 0 && params->tangleMobys[2].moby->mode == 0 &&
        TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->tangleTrigger.trigger, playerPos)) {
        self->timer -= dt;
        if (self->timer < 0.0f) {
            HUDHELP_ForgetHelpWasShown__Fi(-101);
            HUDHELP_showHelp__FPCciUibT3(D_L19_002B6E90, -101, 0xFFFFFFFF, 1, 0);
            self->timer = 20.0f;
        }
    }
    if (params->gearsMoby.moby->flags & 1)
        HELP_ON_ENTER(params->gearsTrigger, D_L19_002B6EB0, -59);
    HELP_ON_ENTER(params->trigger_10, D_L19_002B6EC8, -58);
    HELP_ON_ENTER(params->trigger_14, D_L19_002B6ED0, -62);
    HELP_ON_ENTER(params->trigger_20, D_L19_002B6ED8, -63);
    HELP_ON_ENTER(params->trigger_24, D_L19_002B6EE0, -60);

    if (g_skillPointTempData[0xD] > 0 && g_skillPointTempData[0xD] < 0x40 &&
        g_skillPointTempData[9] >= D_L19_00278784) {
        HUD_oneLiner__FPCcUi(0, 0x765);
        GLOBAL_SetFlagBit__FUiUcUc(0x1D, 0xFF, 0);
        g_skillPointTempData[0xD] = 0x40;
    }
    if (g_skillPointTempData[0xD] == 0x80)
        state->skillPointFailed = 1;
    if (g_skillPointTempData[0xC] > 0 && g_skillPointTempData[0xC] < 0x40 &&
        g_skillPointTempData[8] >= D_L19_00278788) {
        HUD_oneLiner__FPCcUi(0, 0x765);
        GLOBAL_SetFlagBit__FUiUcUc(0x1C, 0xFF, 7);
        g_skillPointTempData[0xC] = 0x40;
    }
}
