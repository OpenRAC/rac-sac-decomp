/* DestroyMoby__21NightWatchmanTakeDown -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the watchman for the skill point while its counter at 0x0D is between 1
 * and 63, then destroys him as any enemy that was taken down.
 */

typedef struct EnemyTakeDown EnemyTakeDown;

typedef struct SkillPointTempData {
    char pad_00[0x9];
    unsigned char takeDowns;                /* 0x09 */
    char pad_0A[0x3];
    unsigned char field_0D;                 /* 0x0D */
} SkillPointTempData;

extern SkillPointTempData g_skillPointTempData;
extern void DestroyMoby__13EnemyTakeDown(EnemyTakeDown *self);

void DestroyMoby__21NightWatchmanTakeDown(EnemyTakeDown *self)
{
    if (g_skillPointTempData.field_0D > 0 && g_skillPointTempData.field_0D < 0x40) {
        g_skillPointTempData.takeDowns++;
    }
    DestroyMoby__13EnemyTakeDown(self);
}
