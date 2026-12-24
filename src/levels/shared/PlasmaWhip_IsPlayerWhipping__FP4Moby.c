/* PlasmaWhip_IsPlayerWhipping__FP4Moby -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the player who holds the whip is in one of its attack states.
 */

typedef struct PLAYER {
    char pad_000[0xAB4];
    short stateId;                  /* 0xAB4 */
} PLAYER;

typedef struct WhipState {
    PLAYER *player;                 /* 0x000 */
} WhipState;

typedef struct Moby {
    char pad_00[0x58];
    WhipState *state;               /* 0x58 */
} Moby;

int PlasmaWhip_IsPlayerWhipping__FP4Moby(Moby *self)
{
    switch (self->state->player->stateId) {
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
        return 1;
    }
    return 0;
}
