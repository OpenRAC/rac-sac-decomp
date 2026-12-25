/* VehicleChallengeController_TypeReset__FP8MobyType -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Restores the skill point counters of the vehicle levels when a level is reset,
 * and clears the ring count.
 */

struct MobyType;

typedef struct SkillPointTempData {
    char pad_00[9];
    unsigned char unk_09;
    unsigned char unk_0A;
    char pad_0B[2];
    unsigned char unk_0D;
    unsigned char unk_0E;
} SkillPointTempData;

extern unsigned int G_levelId;
extern SkillPointTempData g_skillPointTempData;
extern unsigned int g_vcc_ringCount;

void VehicleChallengeController_TypeReset__FP8MobyType(struct MobyType *type)
{
    switch (G_levelId) {
    case 8:
        if (g_skillPointTempData.unk_0D > 0 && g_skillPointTempData.unk_0D < 64)
            g_skillPointTempData.unk_09 = 0;
        break;
    case 17:
        if (g_skillPointTempData.unk_0E > 0 && g_skillPointTempData.unk_0E < 64)
            g_skillPointTempData.unk_0A = 20;
        break;
    case 26:
        if (g_skillPointTempData.unk_0E > 0 && g_skillPointTempData.unk_0E < 64)
            g_skillPointTempData.unk_0A = 0;
        break;
    }
    g_vcc_ringCount = 0;
}
