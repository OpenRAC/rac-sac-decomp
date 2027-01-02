/* DamController_LevelCompleted__FP4Moby -- 216 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ends the level: awards the skill point for its hit counter if that is
 * between 1 and 63, then plays the closing movie, or goes on at once if it was seen before.
 * As in the retail code, one is added to the number of the world and taken away again.
 */

struct Moby;

typedef struct SkillPointTempData {
    char pad_00[0xD];
    unsigned char damHits;          /* 0x0D */
} SkillPointTempData;

extern SkillPointTempData g_skillPointTempData;
extern int G_levelId;
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);
extern void DamController_MovieFinishedCB__FPv(void *context);
extern void VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, int skippable, void (*done)(void *), void *context,
                                              int unk_10, int unk_14);

/* The world a level belongs to; there are three levels in each. */
static __inline__ int GetWorld(int level)
{
    if (level != 0) {
        return (level - 1) / 3 + 1;
    }
    return 0;
}

void DamController_LevelCompleted__FP4Moby(struct Moby *self)
{
    if (g_skillPointTempData.damHits >= 1 && g_skillPointTempData.damHits < 0x40) {
        HUD_oneLiner__FPCcUi(0, 0x765);
        GLOBAL_SetFlagBit__FUiUcUc(0x1F, 0xFF, 2);
        g_skillPointTempData.damHits = 0x40;
    }
    if (!GLOBAL_GetFlagBitU16__FUiUc((GetWorld(G_levelId) - 1) * 2, 4)) {
        VID_MovieRequest__FUibPFPv_vPviT1(4, 1, DamController_MovieFinishedCB__FPv, self, 0, 1);
    } else {
        DamController_MovieFinishedCB__FPv(self);
    }
}
