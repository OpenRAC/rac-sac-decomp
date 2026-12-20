/* CrateAmmoSpawned_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the crate when the damage type is the crate-break type; returns 3
 * when the break reported success, otherwise 0.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/03_kalidon/LEVEL_03_159048.c.
 */

struct Moby;
struct VEC4;

extern int CrateAmmo_Break__FP4MobybN21(struct Moby *moby, unsigned char a, unsigned char b, unsigned char c);

int CrateAmmoSpawned_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    struct Moby *moby, float damage, int type, int strength,
    const struct VEC4 *pos, const struct VEC4 *dir, struct Moby *hit)
{
    if (CrateAmmo_Break__FP4MobybN21(moby, 0, type == 0xA, 1) != 0) {
        return 3;
    }
    return 0;
}
