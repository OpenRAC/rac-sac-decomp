/* CrateAmmoVehicle_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damage callback for a crate vehicle: damage types outside 6..7 break the
 * crate and the result reports whether the break succeeded; types 6 and 7
 * are absorbed.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_15F220.c.
 */

struct VEC4;

struct CrateInfo {
    char pad_00[0x24];
    unsigned char flag_24;      /* 0x24 */
};

struct Moby {
    char pad_00[0x58];
    struct CrateInfo *info;     /* 0x58 */
};

extern int CrateAmmoVehicle_Break__FP4MobybN21(struct Moby *moby, int a, int b, int c);

int CrateAmmoVehicle_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    struct Moby *moby, float damage, int type, int strength,
    const struct VEC4 *pos, const struct VEC4 *dir, struct Moby *hit)
{
    struct CrateInfo *info = moby->info;

    if ((unsigned int)(type - 6) >= 2u) {
        return CrateAmmoVehicle_Break__FP4MobybN21(moby, 0, (unsigned int)(type - 9) < 2u, info->flag_24) ? 3 : 0;
    }
    return 1;
}
