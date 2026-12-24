/* TimedButtonController_RegisterIncorrectPress__Fv -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts a wrong press, ends the streak with its multiplier and fails the
 * skill points for a flawless song.
 */

typedef struct SkillPointTempData {
    char pad_00[8];
    unsigned char count[4]; /* 0x08 */
    unsigned char status[4]; /* 0x0C */
} SkillPointTempData;

extern int D_L02_00349410;
extern float D_L02_0034941C;
extern unsigned int D_L02_00349420;
extern int D_L02_0034942C;
extern unsigned int D_L02_00348E5C;
extern int D_L02_00349418;
extern int G_levelId;
extern SkillPointTempData g_skillPointTempData;

/* Marks a running skill point as failed. */
static __inline__ void FailSkillPoint(int index)
{
    if (g_skillPointTempData.status[index] > 0 && g_skillPointTempData.status[index] < 0x40) {
        g_skillPointTempData.status[index] = 0x80;
    }
}

void TimedButtonController_RegisterIncorrectPress__Fv(void)
{
    if (D_L02_00349410 != 0) {
        D_L02_0034941C = 0.0f;
        D_L02_00349420 = 0xFF0000FF;
    }
    D_L02_00349418 = 1;
    D_L02_0034942C++;
    D_L02_00348E5C++;
    D_L02_00349410 = 0;
    if (G_levelId == 7) {
        FailSkillPoint(0);
    }
    if (G_levelId == 2) {
        FailSkillPoint(1);
    }
}
