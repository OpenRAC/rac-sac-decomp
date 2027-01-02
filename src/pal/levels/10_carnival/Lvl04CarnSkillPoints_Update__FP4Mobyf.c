/* Lvl04CarnSkillPoints_Update__FP4Mobyf -- 104 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Awards the skill point, with its message, once the fourth item has been counted.
 */

typedef struct SkillPointTempData {
    char pad_00[0x9];
    unsigned char count;            /* 0x09 */
    char pad_0A[0x3];
    unsigned char status;           /* 0x0D */
} SkillPointTempData;

extern SkillPointTempData g_skillPointTempData;

extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);

void Lvl04CarnSkillPoints_Update__FP4Mobyf(struct Moby *self, float deltaTime)
{
    SkillPointTempData *data = &g_skillPointTempData;

    if (data->status > 0 && data->status < 64 && data->count == 4) {
        HUD_oneLiner__FPCcUi(0, 1893);
        GLOBAL_SetFlagBit__FUiUcUc(26, 255, 4);
        data->status = 64;
    }
}
