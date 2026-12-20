/* HandleDamage__15BoltThief_Deathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refuses damage (returns -1) while the sub-object's flag at offset 0x7E is
 * set; otherwise forwards the damage to the base death handler.
 */

struct BoltThiefDeathSub {
    unsigned char pad_00[0x7E];
    unsigned char flag;                 /* 0x7E */
};

struct BoltThiefDeathOwner {
    unsigned char pad_00[0x54];
    struct BoltThiefDeathSub *sub;      /* 0x54 */
};

struct BoltThiefDeathInner {
    unsigned char pad_00[0x10];
    struct BoltThiefDeathOwner *owner;  /* 0x10 */
};

struct BoltThiefDeathSelf {
    unsigned char pad_00[0x4];
    struct BoltThiefDeathInner *inner;  /* 0x04 */
};

extern int HandleDamage__16ReallyBasicDeathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    void *self, float damage, int type, int strength,
    const void *direction, const void *impact, void *source);

int HandleDamage__15BoltThief_Deathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    struct BoltThiefDeathSelf *self, float damage, int type, int strength,
    const void *direction, const void *impact, void *source)
{
    struct BoltThiefDeathSub *sub = self->inner->owner->sub;

    if (sub->flag != 0)
        return -1;
    return HandleDamage__16ReallyBasicDeathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
        self, damage, type, strength, direction, impact, source);
}
