/* FinalBossFightController_KlunkTakeDamage__FP4Mobyfff -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes damage dealt to a suit on to Klunk, limited and as a percentage of the
 * suit's full health.
 */

typedef struct BossParams {
    char pad_00[0x4];
    struct Moby *klunk; /* 0x04 */
    struct Moby *kingpin; /* 0x08 */
    struct Moby *roboRatchet; /* 0x0C */
    struct Moby *nefarious; /* 0x10 */
    struct Moby *arena; /* 0x14 */
} BossParams;

typedef struct Moby {
    char pad_00[0x54];
    BossParams *params; /* 0x54 */
} Moby;


struct VEC4;

extern void Klunk_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *klunk, float damage, int type,
    int strength, const struct VEC4 *position, const struct VEC4 *direction, Moby *source);

void FinalBossFightController_KlunkTakeDamage__FP4Mobyfff(Moby *self, float damage, float maxHealth, float limit)
{
    BossParams *params = self->params;

    if (damage > limit) {
        damage = limit;
    }
    Klunk_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(params->klunk, damage / maxHealth * 100.0f, 2, 2, 0, 0, self);
}
