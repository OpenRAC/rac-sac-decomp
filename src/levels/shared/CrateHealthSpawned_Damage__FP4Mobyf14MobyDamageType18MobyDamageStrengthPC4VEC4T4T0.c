/* CrateHealthSpawned_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the spawned health crate, flagged when the damage type is 0xA;
 * returns 3 when the break reported success, otherwise 0.
 *
 * Adapted from rac5-sm-decomp src/levels/03_kalidon/LEVEL_03_159048.c.
 */
typedef struct Moby Moby;
typedef struct VEC4 VEC4;

extern int CrateHealth_Break__FP4MobybN21(Moby *self, int a, int flag, int b);

int CrateHealthSpawned_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float amount, int type, int strength,
    const VEC4 *pos, const VEC4 *dir, Moby *hit)
{
    if (CrateHealth_Break__FP4MobybN21(self, 0, type == 0xA, 1) != 0) {
        return 3;
    }
    return 0;
}
