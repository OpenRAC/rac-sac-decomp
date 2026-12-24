/* Lvl04CarnSkillPoints_Init__FP4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Arms the temporary data of the three carnival skill points that are not earned yet.
 */

typedef struct SkillPointTempData {
    char pad_00[0x9];
    unsigned char count;            /* 0x09 */
    char pad_0A[0x2];
    unsigned char field_0C;         /* 0x0C */
    unsigned char status;           /* 0x0D */
    unsigned char field_0E;         /* 0x0E */
} SkillPointTempData;

extern SkillPointTempData g_skillPointTempData;

extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);

int Lvl04CarnSkillPoints_Init__FP4Moby(struct Moby *self)
{
    if (!GLOBAL_GetFlagBit__FUiUc(26, 4)) {
        g_skillPointTempData.status = 1;
        g_skillPointTempData.count = 0;
    }
    if (!GLOBAL_GetFlagBit__FUiUc(26, 5)) {
        g_skillPointTempData.field_0E = 1;
    }
    if (!GLOBAL_GetFlagBit__FUiUc(26, 3)) {
        g_skillPointTempData.field_0C = 1;
    }
    return 1;
}
