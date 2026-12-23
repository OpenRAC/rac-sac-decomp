/* Level01MuseumHelpManager_Init__FP4Moby -- 628 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the help triggers of the museum and resets the help state and the
 * help messages that have to be shown again.
 */

typedef struct TriggerLink {
    int trigger;
} TriggerLink;

typedef struct MuseumHelpParams {
    TriggerLink doorHelp;       /* 0x00 */
    TriggerLink stealthHelp;    /* 0x04 */
    TriggerLink field_08;       /* 0x08 */
    TriggerLink field_0C;       /* 0x0C */
    TriggerLink ledgeArea;      /* 0x10 */
    TriggerLink field_14;       /* 0x14 */
    TriggerLink visitArea1;     /* 0x18 */
    TriggerLink visitArea2;     /* 0x1C */
    TriggerLink field_20;       /* 0x20 */
    TriggerLink tetherArea;     /* 0x24 */
    TriggerLink climbArea;      /* 0x28 */
    TriggerLink field_2C;       /* 0x2C */
    TriggerLink skillArea;      /* 0x30 */
    TriggerLink hideArea;       /* 0x34 */
    TriggerLink field_38;       /* 0x38 */
    TriggerLink field_3C;       /* 0x3C */
    TriggerLink field_40;       /* 0x40 */
    TriggerLink field_44;       /* 0x44 */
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

extern unsigned char g_moby_firstInit;
extern Moby *D_L01_0026C184;
extern int D_L01_0026C188;
extern SkillPointTempData g_skillPointTempData;
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_PretendHelpWasShown__Fi(int id);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);

static __inline__ int InitLink(TriggerLink *link, int ok)
{
    int found = MOBY_InitTriggerLink__FP11TriggerLink(link) != 0;

    return ok & found;
}

int Level01MuseumHelpManager_Init__FP4Moby(Moby *self)
{
    MuseumHelpParams *params;
    MuseumHelpState *state;
    int ok;

    if (g_moby_firstInit)
        D_L01_0026C184 = self;

    params = self->params;
    ok = 1;
    ok = InitLink(&params->visitArea2, ok);
    ok = InitLink(&params->doorHelp, ok);
    ok = InitLink(&params->stealthHelp, ok);
    ok = InitLink(&params->field_08, ok);
    ok = InitLink(&params->field_0C, ok);
    ok = InitLink(&params->ledgeArea, ok);
    ok = InitLink(&params->field_14, ok);
    ok = InitLink(&params->visitArea1, ok);
    ok = InitLink(&params->field_20, ok);
    ok = InitLink(&params->tetherArea, ok);
    ok = InitLink(&params->climbArea, ok);
    ok = InitLink(&params->field_2C, ok);
    ok = InitLink(&params->skillArea, ok);
    ok = InitLink(&params->hideArea, ok);
    ok = InitLink(&params->field_38, ok);
    ok = InitLink(&params->field_3C, ok);
    ok = InitLink(&params->field_40, ok);
    ok = InitLink(&params->field_44, ok);
    if (!ok)
        return 0;

    state = self->state;
    if (g_moby_firstInit) {
        state->stealthState = 0;
        state->field_10 = 0;
        state->field_11 = 0;
        state->hasHidden = 0;
    } else if (state->stealthState == 1) {
        state->stealthState = 2;
    }

    if (!state->field_10)
        HUDHELP_ForgetHelpWasShown__Fi(-0x68);
    if (!HUDHELP_WasShown__Fi(-0xAB))
        HUDHELP_PretendHelpWasShown__Fi(-0xAA);
    else if (!state->hasHidden)
        HUDHELP_ForgetHelpWasShown__Fi(-0xAA);
    if (D_L01_0026C188 >= 3)
        HUDHELP_ForgetHelpWasShown__Fi(-0x81);

    state->tetherTimer = 0;
    state->climbTimer = 0;
    state->ledgeTime = 0.0f;
    if (!state->field_11 && !GLOBAL_GetFlagBit__FUiUc(0x18, 0))
        g_skillPointTempData.field_0C = 1;
    if (!GLOBAL_GetFlagBit__FUiUc(0x18, 1)) {
        g_skillPointTempData.field_0D = 1;
        g_skillPointTempData.field_09 = 0;
    }
    return 1;
}
