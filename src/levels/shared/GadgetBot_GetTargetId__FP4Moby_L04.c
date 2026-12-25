/* GadgetBot_GetTargetId__FP4Moby -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the target id of an active bot, or 0 when the bot is not active.
 */

typedef struct GadgetBotState {
    char pad_000[0x20C];
    int targetId; /* 0x20C */
} GadgetBotState;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBotState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned char flags; /* 0x64 */
} Moby;

int GadgetBot_GetTargetId__FP4Moby(Moby *self)
{
    if (self->flags & 1) {
        return self->state->targetId;
    }
    return 0;
}
