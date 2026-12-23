/* lvl10HelpTextManager_Init__FP4Moby -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the manager's trigger links, resets its state on the first visit and arms
 * the three skill points that have been neither failed nor earned.
 */

typedef struct TriggerLink {
    void *trigger;
} TriggerLink;

typedef struct HelpTextParams {
    TriggerLink floorTrigger;       /* 0x00 */
    TriggerLink skillPointTrigger;  /* 0x04 */
    TriggerLink fishTrigger;        /* 0x08 */
    TriggerLink gasTanksTrigger;    /* 0x0C */
    TriggerLink minesTrigger;       /* 0x10 */
    TriggerLink monocleTrigger;     /* 0x14 */
} HelpTextParams;

typedef struct HelpTextState {
    unsigned char skillPointFailedA; /* 0x00 */
    unsigned char skillPointFailedB; /* 0x01 */
    unsigned char skillPointFailedC; /* 0x02 */
} HelpTextState;

typedef struct Moby {
    char pad_00[0x54];
    HelpTextParams *params;         /* 0x54 */
    HelpTextState *state;           /* 0x58 */
} Moby;

extern unsigned char g_moby_firstInit;
extern unsigned char D_L29_0032E8AC;
extern unsigned char D_L29_0032E8AD;
extern unsigned char D_L29_0032E8AE;

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);

int lvl10HelpTextManager_Init__FP4Moby(Moby *self)
{
    HelpTextParams *params = self->params;
    HelpTextState *state = self->state;

    MOBY_InitTriggerLink__FP11TriggerLink(&params->floorTrigger);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->skillPointTrigger);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->fishTrigger);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->gasTanksTrigger);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->minesTrigger);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->monocleTrigger);
    if (g_moby_firstInit) {
        state->skillPointFailedA = 0;
        state->skillPointFailedB = 0;
        state->skillPointFailedC = 0;
    }
    if (!state->skillPointFailedA && !GLOBAL_GetFlagBit__FUiUc(0x1F, 4))
        D_L29_0032E8AC = 1;
    if (!state->skillPointFailedB && !GLOBAL_GetFlagBit__FUiUc(0x1F, 5))
        D_L29_0032E8AD = 1;
    if (!state->skillPointFailedC && !GLOBAL_GetFlagBit__FUiUc(0x1F, 6))
        D_L29_0032E8AE = 1;
    return 1;
}
