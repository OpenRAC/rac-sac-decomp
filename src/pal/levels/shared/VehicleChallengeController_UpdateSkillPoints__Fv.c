/* VehicleChallengeController_UpdateSkillPoints__Fv -- 452 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Checks the skill points of the vehicle levels when a challenge ends: each
 * one still being tracked whose counter meets its goal is announced and saved.
 */

typedef struct SkillPointTempData {
    unsigned char pad_00[8];
    unsigned char count[4];  /* 0x08 */
    unsigned char status[4]; /* 0x0C: 1..63 while tracked, 64 once awarded */
} SkillPointTempData;

extern unsigned int G_levelId;
extern SkillPointTempData g_skillPointTempData;

extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);

#define SKILL_POINT_AWARDED 64
#define SKILL_POINT_MESSAGE 0x765

#define IS_TRACKED(i) (g_skillPointTempData.status[i] > 0 && g_skillPointTempData.status[i] < SKILL_POINT_AWARDED)

void VehicleChallengeController_UpdateSkillPoints__Fv(void)
{
    switch (G_levelId) {
    case 8:
        if (IS_TRACKED(1) && g_skillPointTempData.count[1] == 15) {
            HUD_oneLiner__FPCcUi(0, SKILL_POINT_MESSAGE);
            GLOBAL_SetFlagBit__FUiUcUc(25, 0xFF, 7);
            g_skillPointTempData.status[1] = SKILL_POINT_AWARDED;
        }
        break;
    case 17:
        if (IS_TRACKED(0) && g_skillPointTempData.count[0] == 8) {
            HUD_oneLiner__FPCcUi(0, SKILL_POINT_MESSAGE);
            GLOBAL_SetFlagBit__FUiUcUc(28, 0xFF, 0);
            g_skillPointTempData.status[0] = SKILL_POINT_AWARDED;
        }
        if (IS_TRACKED(2) && g_skillPointTempData.count[2] != 0) {
            g_skillPointTempData.count[2]--;
        }
        break;
    case 26:
        if (IS_TRACKED(2) && g_skillPointTempData.count[2] >= 5) {
            HUD_oneLiner__FPCcUi(0, SKILL_POINT_MESSAGE);
            GLOBAL_SetFlagBit__FUiUcUc(30, 0xFF, 7);
            g_skillPointTempData.status[2] = SKILL_POINT_AWARDED;
        }
        if (IS_TRACKED(0) && g_skillPointTempData.count[0] != 0) {
            HUD_oneLiner__FPCcUi(0, SKILL_POINT_MESSAGE);
            GLOBAL_SetFlagBit__FUiUcUc(30, 0xFF, 5);
            g_skillPointTempData.status[0] = SKILL_POINT_AWARDED;
        }
        break;
    }
}
