/* MOBY_ComputeWeaponXP__FPC4MobyRC10DamageInfo -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * For an enemy moby hit by the given damage kind, counts the kill in the
 * skill point data and returns its experience value; otherwise returns 0.
 */

struct MobyClassInfo {
    char pad_00[0x4B];
    unsigned char category; /* 0x4B */
};

struct Moby {
    char pad_00[0x40];
    struct MobyClassInfo *info; /* 0x40 */
};

struct DamageInfo {
    int kind; /* 0x00 */
};

struct SkillPointTempData {
    char pad_00[6];
    unsigned short kills; /* 0x06 */
};

extern struct SkillPointTempData g_skillPointTempData;

extern int MOBY_GetExpValue__FPC4Moby(const struct Moby *moby);

float MOBY_ComputeWeaponXP__FPC4MobyRC10DamageInfo(const struct Moby *moby, const struct DamageInfo *damage)
{
    if (moby != 0 && moby->info->category == 1 && damage->kind == 3) {
        g_skillPointTempData.kills++;
        return (float)MOBY_GetExpValue__FPC4Moby(moby);
    }
    return 0.0f;
}
