/* Level05CasinoSkillManager_Update__FP4Mobyf -- 108 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Awards the casino's skill point, with its message, once the counter has reached
 * twenty while the challenge is running, and marks the challenge as done.
 */

typedef struct Moby Moby;

typedef struct SkillPointTempData {
    char pad_00[8];
    unsigned char count;            /* 0x08 */
    char pad_09[3];
    unsigned char progress;         /* 0x0C */
    char pad_0D[3];
} SkillPointTempData;

extern SkillPointTempData g_skillPointTempData;

extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);

static __inline__ void CheckSkillPoint(SkillPointTempData *data)
{
    if (data->progress > 0 && data->progress < 0x40 && data->count >= 20) {
        HUD_oneLiner__FPCcUi(0, 0x765);
        GLOBAL_SetFlagBit__FUiUcUc(27, 0xFF, 1);
        data->progress = 0x40;
    }
}

void Level05CasinoSkillManager_Update__FP4Mobyf(Moby *self, float dt)
{
    CheckSkillPoint(&g_skillPointTempData);
}
