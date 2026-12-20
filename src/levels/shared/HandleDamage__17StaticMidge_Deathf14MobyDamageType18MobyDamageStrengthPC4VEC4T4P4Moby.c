/* HandleDamage__17StaticMidge_Deathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refuses damage (returns -1) while the sub-object's flag at offset 0x4D is
 * set; otherwise forwards the damage to the base death handler.
 */

struct StaticMidgeDeathSub {
    unsigned char pad_00[0x4D];
    unsigned char flag;                 /* 0x4D */
};

struct StaticMidgeDeathOwner {
    unsigned char pad_00[0x54];
    struct StaticMidgeDeathSub *sub;      /* 0x54 */
};

struct StaticMidgeDeathInner {
    unsigned char pad_00[0x10];
    struct StaticMidgeDeathOwner *owner;  /* 0x10 */
};

struct StaticMidgeDeathSelf {
    unsigned char pad_00[0x4];
    struct StaticMidgeDeathInner *inner;  /* 0x04 */
};

extern int HandleDamage__16ReallyBasicDeathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    void *self, float damage, int type, int strength,
    const void *direction, const void *impact, void *source);

int HandleDamage__17StaticMidge_Deathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    struct StaticMidgeDeathSelf *self, float damage, int type, int strength,
    const void *direction, const void *impact, void *source)
{
    struct StaticMidgeDeathSub *sub = self->inner->owner->sub;

    if (sub->flag != 0)
        return -1;
    return HandleDamage__16ReallyBasicDeathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
        self, damage, type, strength, direction, impact, source);
}
