/* PirateCannoneer_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the cannoneer up at the first hit: spawns its explosion, sets its mode to 1 and sets two of its flags.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern void PirateShared_SpawnExplosion__FP4MobyP18SporesplosionGroup(struct Moby *moby, void *group);

int PirateCannoneer_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *moby, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    PirateShared_SpawnExplosion__FP4MobyP18SporesplosionGroup(moby, moby->state);
    moby->mode = 1;
    moby->flags |= 0x28;
    return 0;
}
