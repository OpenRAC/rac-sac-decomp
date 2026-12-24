/* Lvl04KingpinChaseEvent_Init__FP4Moby -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the intro of the chase as not yet shown the first time the level is set up.
 */

typedef struct ChaseEventState {
    unsigned char introShown;       /* 0x00 */
} ChaseEventState;

typedef struct Moby {
    char pad_00[0x58];
    ChaseEventState *state;         /* 0x58 */
} Moby;

extern unsigned char g_moby_firstInit;

int Lvl04KingpinChaseEvent_Init__FP4Moby(Moby *self)
{
    ChaseEventState *state = self->state;

    if (g_moby_firstInit)
        state->introShown = 0;
    return 1;
}
