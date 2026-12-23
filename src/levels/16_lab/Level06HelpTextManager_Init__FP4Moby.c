/* Level06HelpTextManager_Init__FP4Moby -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the manager's trigger and moby links, resets its state on the first
 * visit and arms the hints whose flags have not been set yet.
 */

struct TriggerLink;
struct MobyLink;

typedef struct HelpParams {
    int triggersA[4];                       /* 0x00 */
    int mobysA[4];                          /* 0x10 */
    int triggersB[3];                       /* 0x20 */
    int mobysB[3];                          /* 0x2C */
    int trigger_38;                         /* 0x38 */
    int trigger_3C;                         /* 0x3C */
    int triggersC[2];                       /* 0x40 */
    int moby_48;                            /* 0x48 */
    int trigger_4C;                         /* 0x4C */
} HelpParams;

typedef struct HelpState {
    unsigned char field_00;                 /* 0x00 */
    unsigned char field_01;                 /* 0x01 */
    unsigned char field_02;                 /* 0x02 */
    float timer;                            /* 0x04 */
} HelpState;

typedef struct Moby {
    char pad_00[0x54];
    HelpParams *params;                     /* 0x54 */
    HelpState *state;                       /* 0x58 */
} Moby;

typedef struct SkillPointTempData {
    char pad_00[9];
    unsigned char field_09;                 /* 0x09 */
    char pad_0A[3];
    unsigned char field_0D;                 /* 0x0D */
    char pad_0E[2];
} SkillPointTempData;

extern void GU_SetupTriggerLinkArray__FP11TriggerLinkUi(struct TriggerLink *links, unsigned int count);
extern void GU_SetupMobyLinkArray__FP8MobyLinkUi(struct MobyLink *links, unsigned int count);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern unsigned char g_moby_firstInit;
extern unsigned char D_L16_00326D2C;
extern SkillPointTempData g_skillPointTempData;

int Level06HelpTextManager_Init__FP4Moby(Moby *self)
{
    HelpParams *params = self->params;
    HelpState *state = self->state;

    GU_SetupTriggerLinkArray__FP11TriggerLinkUi((struct TriggerLink *)params->triggersA, 4);
    GU_SetupTriggerLinkArray__FP11TriggerLinkUi((struct TriggerLink *)params->triggersB, 3);
    GU_SetupMobyLinkArray__FP8MobyLinkUi((struct MobyLink *)params->mobysA, 4);
    GU_SetupMobyLinkArray__FP8MobyLinkUi((struct MobyLink *)params->mobysB, 3);
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)&params->trigger_38);
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)&params->trigger_3C);
    GU_SetupTriggerLinkArray__FP11TriggerLinkUi((struct TriggerLink *)params->triggersC, 2);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)&params->moby_48, 0);
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)&params->trigger_4C);
    if (g_moby_firstInit) {
        state->field_00 = 0;
        state->field_02 = 1;
        state->field_01 = 0;
    }
    state->timer = 90.0f;
    if (!state->field_00 && !GLOBAL_GetFlagBit__FUiUc(0x1B, 6)) {
        D_L16_00326D2C = 1;
    }
    if (!state->field_01 && !GLOBAL_GetFlagBit__FUiUc(0x1B, 7)) {
        g_skillPointTempData.field_0D = 1;
        g_skillPointTempData.field_09 = 0;
    }
    return 1;
}
