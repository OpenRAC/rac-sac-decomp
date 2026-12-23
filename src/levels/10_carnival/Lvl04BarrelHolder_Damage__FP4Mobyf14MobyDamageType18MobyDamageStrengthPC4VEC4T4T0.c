/* Lvl04BarrelHolder_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damage handler of the barrel holder: it blows up when the attacker is of one
 * particular moby type. It never reports damage.
 */

typedef struct MobyType {
    char pad[0x30];
    unsigned int id;                    /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad[0x40];
    MobyType *type;                     /* 0x40 */
} Moby;

extern void Lvl04BarrelHolder_Asplode__FP4Moby(Moby *moby);

int Lvl04BarrelHolder_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int damageType, int damageStrength, const void *pos,
    const void *dir, Moby *attacker)
{
    if (attacker->type->id == 0xA36B73B4) {
        Lvl04BarrelHolder_Asplode__FP4Moby(self);
    }
    return 0;
}

