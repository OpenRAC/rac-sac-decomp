/* Level01MuseumHelpManager_Update__FP4Mobyf -- 1804 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shows the museum's help messages as the player reaches their triggers, and
 * awards the two skill points of the level.
 */

typedef struct Trigger Trigger;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct PlayerState {
    int unk_00;
} PlayerState;

typedef struct PLAYER {
    char pad_000[0xAB8];
    PlayerState *state;         /* 0xAB8 */
    char pad_ABC[0xBB4 - 0xABC];
    PlayerState ledgeState;     /* 0xBB4 */
} PLAYER;

typedef struct MuseumHelpParams {
    Trigger *doorHelp;          /* 0x00 */
    Trigger *stealthHelp;       /* 0x04 */
    Trigger *field_08;          /* 0x08 */
    Trigger *field_0C;          /* 0x0C */
    Trigger *ledgeArea;         /* 0x10 */
    Trigger *field_14;          /* 0x14 */
    Trigger *visitArea1;        /* 0x18 */
    Trigger *visitArea2;        /* 0x1C */
    Trigger *field_20;          /* 0x20 */
    Trigger *tetherArea;        /* 0x24 */
    Trigger *climbArea;         /* 0x28 */
    Trigger *field_2C;          /* 0x2C */
    Trigger *skillArea;         /* 0x30 */
    Trigger *hideArea;          /* 0x34 */
    Trigger *field_38;          /* 0x38 */
    Trigger *field_3C;          /* 0x3C */
    Trigger *field_40;          /* 0x40 */
    Trigger *field_44;          /* 0x44 */
} MuseumHelpParams;

typedef struct MuseumHelpState {
    int stealthState;           /* 0x00 */
    int climbTimer;             /* 0x04 */
    int tetherTimer;            /* 0x08 */
    float ledgeTime;            /* 0x0C */
    unsigned char field_10;     /* 0x10 */
    unsigned char field_11;     /* 0x11 */
    unsigned char hasHidden;    /* 0x12 */
} MuseumHelpState;

typedef struct Moby {
    char pad_00[0x54];
    MuseumHelpParams *params;   /* 0x54 */
    MuseumHelpState *state;     /* 0x58 */
} Moby;

typedef struct SkillPointTempData {
    char pad_00[0x9];
    unsigned char field_09;     /* 0x09 */
    char pad_0A[0xC - 0xA];
    unsigned char field_0C;     /* 0x0C */
    unsigned char field_0D;     /* 0x0D */
} SkillPointTempData;

extern PLAYER *g_pActivePlayer;
extern int D_L01_0026C188;
extern SkillPointTempData g_skillPointTempData;
extern const char D_L01_002A7968[];
extern const char D_L01_002A8388[];
extern const char D_L01_002A8390[];
extern const char D_L01_002A8398[];
extern const char D_L01_002A83A0[];
extern const char D_L01_002A83A8[];
extern const char D_L01_002A83B0[];
extern const char D_L01_002A83B8[];
extern const char D_L01_002A83D0[];
extern const char D_L01_002A83D8[];
extern const char D_L01_002A83F0[];
extern const char D_L01_002A83F8[];
extern const char D_L01_002A8400[];
extern const char D_L01_002A8408[];
extern const char D_L01_002A8410[];
extern const char D_L01_002A8418[];
extern const char D_L01_002A8438[];
extern const char D_L01_002A8450[];
extern const VEC3 *GAMETARGET_GetTargetPos__Fv(void);
extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const Trigger *trigger);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern int HUDHELP_WasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_PretendHelpWasShown__Fi(int id);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern int HideObject_IsActive__Fv(void);
extern int Alert_IsPlayerEngaged__Fv(void);
extern unsigned int CONTROLLER_GetButtonsDown__FUi(unsigned int pad);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);

#define SHOW_HELP(text, id, once) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, once, 0); \
    } while (0)

#define SHOW_HELP_INSIDE(area, text, id, once) \
    do { \
        if (!HUDHELP_WasShown__Fi(id) && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(area, pos)) \
            HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, once, 0); \
    } while (0)

#define MARK_VISITED(area, bit) \
    do { \
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(area, pos) && !GLOBAL_GetFlagBit__FUiUc(0xAD, bit)) \
            GLOBAL_SetFlagBit__FUiUcUc(0xAD, 1, bit); \
    } while (0)

void Level01MuseumHelpManager_Update__FP4Mobyf(Moby *self, float dt)
{
    const VEC3 *pos = GAMETARGET_GetTargetPos__Fv();
    MuseumHelpParams *params = self->params;
    MuseumHelpState *state = self->state;

    if (D_L01_0026C188 >= 3)
        SHOW_HELP(D_L01_002A7968, -0x81, 1);
    SHOW_HELP_INSIDE(params->doorHelp, D_L01_002A8388, -0xE, 1);
    MARK_VISITED(params->visitArea1, 0);
    SHOW_HELP_INSIDE(params->field_40, D_L01_002A8390, -0xC4, 1);
    SHOW_HELP_INSIDE(params->field_14, D_L01_002A8398, -0x1F, 1);
    SHOW_HELP_INSIDE(params->field_0C, D_L01_002A83A0, -0x12, 1);

    if (!state->hasHidden) {
        state->hasHidden = HideObject_IsActive__Fv();
        SHOW_HELP_INSIDE(params->hideArea, D_L01_002A83A8, -0xAB, 1);
        if (HUDHELP_WasShown__Fi(-0xAB))
            SHOW_HELP_INSIDE(params->hideArea, D_L01_002A83B0, -0xAA, 1);
    }

    if (!HUDHELP_WasShown__Fi(-0x84) && GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->ledgeArea)
        && g_pActivePlayer->state == &g_pActivePlayer->ledgeState) {
        state->ledgeTime += 1.0f / 25.0f;
        if (state->ledgeTime >= 8.0f)
            SHOW_HELP(D_L01_002A83B8, -0x84, 1);
    }
    MARK_VISITED(params->visitArea2, 1);
    SHOW_HELP_INSIDE(params->stealthHelp, D_L01_002A83D0, -0x13, 1);

    if (state->stealthState == 2) {
        HUDHELP_ForgetHelpWasShown__Fi(-0x14);
        SHOW_HELP(D_L01_002A83D8, -0x14, 1);
        state->stealthState = 0;
    }

    SHOW_HELP_INSIDE(params->field_08, D_L01_002A83F0, -0x82, 1);
    SHOW_HELP_INSIDE(params->field_38, D_L01_002A83F8, -0xB9, 1);
    SHOW_HELP_INSIDE(params->field_20, D_L01_002A8400, -0x15, 1);
    SHOW_HELP_INSIDE(params->field_2C, D_L01_002A8408, -0x18, 1);
    SHOW_HELP_INSIDE(params->field_3C, D_L01_002A8410, -0x158, 0);

    if (CONTROLLER_GetButtonsDown__FUi(2) & 0x300)
        HUDHELP_PretendHelpWasShown__Fi(-0xE1);
    SHOW_HELP_INSIDE(params->field_44, 0, -0xE1, 1);

    if (HUDHELP_WasShown__Fi(-0x68) && !state->field_10) {
        if (--state->tetherTimer <= 0 && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->tetherArea, pos)) {
            state->tetherTimer = 500;
            HUDHELP_ForgetHelpWasShown__Fi(-0x69);
            SHOW_HELP(D_L01_002A8418, -0x69, 1);
        }
    } else if (!Alert_IsPlayerEngaged__Fv() && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->tetherArea, pos)) {
        state->tetherTimer = 250;
        SHOW_HELP(D_L01_002A8438, -0x68, 1);
    }

    if (state->climbTimer > 0) {
        state->climbTimer--;
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->climbArea, pos)) {
            state->climbTimer = 0;
        } else if (state->climbTimer <= 0) {
            HUDHELP_ForgetHelpWasShown__Fi(-0x17);
            SHOW_HELP(D_L01_002A8450, -0x17, 1);
            state->climbTimer = 500;
        }
    }

    if (g_skillPointTempData.field_0D > 0 && g_skillPointTempData.field_0D < 0x40 && g_skillPointTempData.field_09 >= 0x10) {
        HUD_oneLiner__FPCcUi(0, 0x765);
        GLOBAL_SetFlagBit__FUiUcUc(0x18, 0xFF, 1);
        g_skillPointTempData.field_0D = 0x40;
    }
    if (g_skillPointTempData.field_0C > 0 && g_skillPointTempData.field_0C < 0x40
        && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->skillArea, pos)) {
        HUD_oneLiner__FPCcUi(0, 0x765);
        GLOBAL_SetFlagBit__FUiUcUc(0x18, 0xFF, 0);
        g_skillPointTempData.field_0C = 0x40;
    }
    if (g_skillPointTempData.field_0C == 0x80)
        state->field_11 = 1;
}
