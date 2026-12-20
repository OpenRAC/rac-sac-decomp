/* HandleDamage__18Doppleganger_Deathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refuses damage (returns -1) while the sub-object's flag at offset 0x84 is
 * set; otherwise forwards the damage to the base death handler.
 */

struct DopplegangerDeathSub {
    unsigned char pad_00[0x84];
    unsigned char flag;                 /* 0x84 */
};

struct DopplegangerDeathOwner {
    unsigned char pad_00[0x54];
    struct DopplegangerDeathSub *sub;      /* 0x54 */
};

struct DopplegangerDeathInner {
    unsigned char pad_00[0x10];
    struct DopplegangerDeathOwner *owner;  /* 0x10 */
};

struct DopplegangerDeathSelf {
    unsigned char pad_00[0x4];
    struct DopplegangerDeathInner *inner;  /* 0x04 */
};

extern int HandleDamage__16ReallyBasicDeathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    void *self, float damage, int type, int strength,
    const void *direction, const void *impact, void *source);

int HandleDamage__18Doppleganger_Deathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    struct DopplegangerDeathSelf *self, float damage, int type, int strength,
    const void *direction, const void *impact, void *source)
{
    struct DopplegangerDeathSub *sub = self->inner->owner->sub;

    if (sub->flag != 0)
        return -1;
    return HandleDamage__16ReallyBasicDeathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
        self, damage, type, strength, direction, impact, source);
}
