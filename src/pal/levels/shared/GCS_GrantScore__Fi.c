/* GCS_GrantScore__Fi -- 344 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Adds points to the score, awards the two skill points that depend on this level
 * and shows the new score on the HUD.
 */

typedef struct GCS_Globals {
    char pad_00000[0x44198];
    int score;                      /* 0x44198 */
} GCS_Globals;

/* Progress of the skill points: 1 to 0x3F while running, 0x40 when won. */
typedef struct SkillPointTempData {
    char pad_00[9];
    unsigned char count;            /* 0x09 */
    char pad_0A[2];
    unsigned char scoreState;       /* 0x0C */
    unsigned char countState;       /* 0x0D */
} SkillPointTempData;

extern GCS_Globals g_gcs;
extern int G_levelId;
extern SkillPointTempData g_skillPointTempData;

extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern void HUD_SetHudHealthScore__Fi(int score);
extern void HUD_ShowHealth__Fi(int frames);

static __inline__ int IsRunning(unsigned char state)
{
    return state > 0 && state < 0x40;
}

static __inline__ void AwardSkillPoint(unsigned char bit)
{
    HUD_oneLiner__FPCcUi(0, 0x765);
    GLOBAL_SetFlagBit__FUiUcUc(30, 0xFF, bit);
}

void GCS_GrantScore__Fi(int points)
{
    g_gcs.score += points;
    if (G_levelId == 24) {
        if (IsRunning(g_skillPointTempData.scoreState)) {
            if (GLOBALVARS_IsInReplayMode__Fv()) {
                if (g_gcs.score >= 1300.0f) {
                    AwardSkillPoint(1);
                    g_skillPointTempData.scoreState = 0x40;
                }
            } else {
                if (g_gcs.score >= 825.0f) {
                    AwardSkillPoint(1);
                    g_skillPointTempData.scoreState = 0x40;
                }
            }
        }
        if (IsRunning(g_skillPointTempData.countState)) {
            if (g_skillPointTempData.count == 3) {
                AwardSkillPoint(2);
                g_skillPointTempData.countState = 0x40;
            }
        }
    }
    HUD_SetHudHealthScore__Fi(g_gcs.score);
    HUD_ShowHealth__Fi(75);
}
