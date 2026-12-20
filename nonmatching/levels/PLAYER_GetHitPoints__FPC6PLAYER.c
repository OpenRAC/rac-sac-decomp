/* PLAYER_GetHitPoints__FPC6PLAYER -- 72 bytes. LEVEL1.REL 0x17B408 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1F; 1 of 18 words differ.
 * With the span5b assembler of OpenRAC/rac5-sm-decomp
 * (tools/compiler/build_gnu_ee.sh span5b) behind the gnu-ee-20261015
 * preprocessor and compiler, a route this project has not qualified, it
 * links exactly at all 30 placements.
 * Everything matches except how the 32-bit low-word mask is synthesized:
 * retail builds it with an add-immediate of minus one followed by a shift,
 * while the compiled output uses a load-upper-immediate followed by the
 * same shift. Mismatch class: constant materialization.
 *
 * Returns the unaligned eight-byte field at offset 0x274 of the player
 * record as a two-word struct, read with the unaligned load pair and
 * repacked.
 *
 * Reopen with the field read as a 64-bit integer (for example via a long
 * long member or union) and split into the two words explicitly, or with an
 * explicit 64-bit mask literal, since the way the constant enters the
 * expression decides which synthesis the compiler picks.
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
