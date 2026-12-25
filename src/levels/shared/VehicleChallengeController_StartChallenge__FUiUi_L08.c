/* VehicleChallengeController_StartChallenge__FUiUi -- 544 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts one of the vehicle challenges of a level: restarts the level without continue point and
 * enemy count, opens the attempts at the skill points that are not won yet, and sets the timer or
 * the ring count of the chosen kind of challenge.
 */

typedef struct SkillPointTempData {
    char pad_00[8];
    unsigned char field_08;                 /* 0x08 */
    char pad_09;
    unsigned char field_0A;                 /* 0x0A */
    char pad_0B;
    unsigned char field_0C;                 /* 0x0C */
    unsigned char field_0D;                 /* 0x0D */
    unsigned char field_0E;                 /* 0x0E */
} SkillPointTempData;

extern SkillPointTempData g_skillPointTempData;
extern unsigned int G_levelId;
extern unsigned int D_L08_001F06A8;
extern float D_L08_001F06AC;
extern int g_vcc_ringCount;
extern unsigned int D_L08_001F06B4;
extern float D_L08_001F06BC;
extern int VehicleChallengeGlobal_GetSectionPlayedCount__FUiUi(unsigned int challenge, int level);
extern void RENDEREFFECT_ActivateRevisitText__Fv(void);
extern void VehicleFormation_ResetEnemyNumber__Fv(void);
extern void ContinuePoint_ResetActive__Fv(void);
extern void LEVEL_RequestRestart__Fv(void);
extern void HUDROUNDCOUNTER_Terminate__Fv(void);
extern int GLOBAL_GetFlagBit__FUiUc(unsigned int index, unsigned char bit);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern unsigned int VehicleChallengeController_GetCurrentChallenge__Fv(void);

/* The skill point is not won yet. */
static __inline__ int IsOpen(unsigned int index, int bit)
{
    return !GLOBAL_GetFlagBit__FUiUc(index, bit);
}

void VehicleChallengeController_StartChallenge__FUiUi(unsigned int challenge, unsigned int unused)
{
    D_L08_001F06A8 = challenge;
    if (VehicleChallengeGlobal_GetSectionPlayedCount__FUiUi(challenge, G_levelId))
        RENDEREFFECT_ActivateRevisitText__Fv();
    VehicleFormation_ResetEnemyNumber__Fv();
    ContinuePoint_ResetActive__Fv();
    LEVEL_RequestRestart__Fv();
    HUDROUNDCOUNTER_Terminate__Fv();
    switch (G_levelId) {
    case 8:
        if (IsOpen(25, 6))
            g_skillPointTempData.field_0C = 1;
        if (IsOpen(25, 7))
            g_skillPointTempData.field_0D = 1;
        break;
    case 17:
        if (IsOpen(28, 0)) {
            g_skillPointTempData.field_0C = 1;
            g_skillPointTempData.field_08 = 0;
        }
        if (IsOpen(28, 1))
            g_skillPointTempData.field_0D = 1;
        if (IsOpen(28, 2)) {
            g_skillPointTempData.field_0E = 1;
            g_skillPointTempData.field_0A = 20;
        }
        break;
    case 26:
        if (IsOpen(30, 7))
            g_skillPointTempData.field_0E = 1;
        if (IsOpen(30, 6) && VehicleChallengeController_GetCurrentChallenge__Fv() == 1)
            g_skillPointTempData.field_0D = 1;
        if (IsOpen(30, 5))
            g_skillPointTempData.field_0C = 1;
        if (IsOpen(181, 1))
            GLOBAL_SetFlagBit__FUiUcUc(181, 1, 1);
        break;
    }
    switch (VehicleChallengeController_GetCurrentChallenge__Fv()) {
    case 0:
        break;
    case 1: {
        float limit = D_L08_001F06BC;

        D_L08_001F06B4 = limit;
        D_L08_001F06AC = limit;
        break;
    }
    case 2:
        g_vcc_ringCount = 0;
        break;
    }
}
