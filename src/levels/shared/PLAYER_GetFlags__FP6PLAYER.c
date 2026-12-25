/* PLAYER_GetFlags__FP6PLAYER -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns a copy of the 16 bytes of flags of the player. The flags type is packed,
 * so neither side is known to be aligned.
 */

typedef struct __attribute__((packed)) {
    long long low;
    long long high;
} PLR_FLAGS;

typedef struct __attribute__((packed)) {
    char pad_000[0x264];
    PLR_FLAGS flags; /* 0x264 */
} PLAYER;

PLR_FLAGS PLAYER_GetFlags__FP6PLAYER(PLAYER *self)
{
    return self->flags;
}
