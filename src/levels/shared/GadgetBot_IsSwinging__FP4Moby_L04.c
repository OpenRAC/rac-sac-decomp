/* GadgetBot_IsSwinging__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the swing state of a gadget bot in use is active, as the swing
 * the bot hangs on; the player bot has a swing state of its own.
 */

typedef struct GadgetBotSwing {
    char pad_00[0xD4];
} GadgetBotSwing;

typedef struct BotState {
    char pad_00[0xDC];
    GadgetBotSwing swing;           /* 0x0DC */
    GadgetBotSwing playerSwing;     /* 0x1B0 */
} BotState;

typedef struct Moby {
    char pad_00[0x58];
    BotState *state;                /* 0x58 */
    char pad_5C[8];
    unsigned char flags;            /* 0x64, bit 0: in use */
} Moby;

typedef struct PlayerBot {
    Moby *moby;                     /* 0x00 */
} PlayerBot;

extern PlayerBot D_L04_00289A14;

extern Moby *IsActive__14GadgetBotSwing(GadgetBotSwing *self);

int GadgetBot_IsSwinging__FP4Moby(Moby *self)
{
    BotState *state;

    if (!(self->flags & 1))
        return 0;
    state = self->state;
    if (self == D_L04_00289A14.moby)
        return (int)IsActive__14GadgetBotSwing(&state->playerSwing);
    return (int)IsActive__14GadgetBotSwing(&state->swing);
}
