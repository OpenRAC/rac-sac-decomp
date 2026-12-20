/* CrateHealth_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies a damage type to a crate: one damage kind destroys the crate
 * without the nano-tech effect, the others break it; the result reports
 * whether the crate was broken.
 */

struct Moby;

extern void CrateHealth_DestoryNoNanoTech__FP4Moby(struct Moby *moby);
extern int CrateHealth_Break__FP4MobybN21(struct Moby *moby, int a, int b, int c);

int CrateHealth_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(struct Moby *moby, float amount, int damageType, int strength, const void *pos)
{
    int result;

    if (damageType != 0xD) {
        result = CrateHealth_Break__FP4MobybN21(moby, 0, damageType == 0xA, 0) ? 3 : 0;
    } else {
        CrateHealth_DestoryNoNanoTech__FP4Moby(moby);
        result = 3;
    }
    return result;
}
