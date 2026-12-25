/* GadgetBot_IsElectrified__FP4Moby -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether an active bot is electrified.
 */

typedef struct GadgetBotState {
    char pad_000[0x22C];
    int electrified; /* 0x22C */
} GadgetBotState;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBotState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned char flags; /* 0x64 */
} Moby;

int GadgetBot_IsElectrified__FP4Moby(Moby *self)
{
    if (self->flags & 1) {
        return self->state->electrified == 1;
    }
    return 0;
}
