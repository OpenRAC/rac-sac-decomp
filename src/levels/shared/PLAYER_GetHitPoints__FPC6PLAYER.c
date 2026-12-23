/* PLAYER_GetHitPoints__FPC6PLAYER -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns an unaligned 64-bit field of the player record (at offset 0x274)
 * as one value.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_03B368.c.
 */

struct PLAYER_Pair {
    unsigned int low;
    int high;
};

struct PLAYER {
    char pad_00[0x274];
    struct PLAYER_Pair value;   /* 0x274: unaligned 64-bit field */
} __attribute__((packed));

struct PLAYER_Pair PLAYER_GetHitPoints__FPC6PLAYER(const struct PLAYER *player)
{
    struct PLAYER_Pair pair = player->value;
    return pair;
}
