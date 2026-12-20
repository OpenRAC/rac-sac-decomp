/* CrateAmmo_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles a damage hit on an ammo crate by damage type: some types are
 * ignored, one destroys the crate without ammo, and the rest go through the
 * break helper.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_15F220.c.
 */
extern int CrateAmmo_Break__FP4MobybN21(void *self, int a, int b, int c);
extern void CrateAmmo_DestoryNoAmmo__FP4Moby(void *self);

int CrateAmmo_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(void *self, float f, int damage_type, int strength, const void *pos)
{
    if ((unsigned int)(damage_type - 6) < 2u) {
        return 1;
    }
    if (damage_type != 13) {
        return CrateAmmo_Break__FP4MobybN21(self, 0, (unsigned int)(damage_type - 9) < 2u, 0) ? 3 : 0;
    }
    CrateAmmo_DestoryNoAmmo__FP4Moby(self);
    return 3;
}
