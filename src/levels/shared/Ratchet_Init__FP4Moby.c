/* Ratchet_Init__FP4Moby -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up Ratchet's object: points its state at the player data stored inside it, clears that data
 * and connects it to the moby. Returns the result of the connection.
 */

typedef struct RATCHET { char bytes[0x1400]; } RATCHET;

typedef struct RatchetState {
    RATCHET *player;                /* 0x00 */
    char pad_04[0xC];
    RATCHET storage;                /* 0x10 */
} RatchetState;

typedef struct Moby {
    char pad_00[0x58];
    RatchetState *state;            /* 0x58 */
} Moby;

extern void *memset(void *s, int c, unsigned int n);
extern int RATCHET_SetMoby__FP7RATCHETP4Moby(RATCHET *ratchet, Moby *moby);

int Ratchet_Init__FP4Moby(Moby *moby)
{
    RatchetState *state = moby->state;
    RATCHET *player = &state->storage;

    state->player = player;
    memset(player, 0, sizeof(RATCHET));
    return RATCHET_SetMoby__FP7RATCHETP4Moby(player, moby);
}
