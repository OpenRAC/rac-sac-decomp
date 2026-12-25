/* GadgetBot_ResetFlags__FP4Moby -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears bits 1 and 2 of the flags of a gadget bot.
 */

typedef struct BotState {
    char pad_00[0x21C];
    unsigned int flags;             /* 0x21C */
} BotState;

typedef struct Moby {
    char pad_00[0x58];
    BotState *state;                /* 0x58 */
} Moby;

void GadgetBot_ResetFlags__FP4Moby(Moby *self)
{
    BotState *state = self->state;

    state->flags &= ~2;
    state->flags &= ~4;
}
