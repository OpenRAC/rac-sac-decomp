/* GadgetBot_Swing__FP4MobyT0 -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hangs a gadget bot, the player bot by default, on a swing. Bots that are not
 * in use or stand in the stack are refused.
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

extern int GadgetBot_IsInStack__FP4Moby(Moby *self);
extern int Activate__14GadgetBotSwingP4Moby(GadgetBotSwing *self, Moby *swing);

int GadgetBot_Swing__FP4MobyT0(Moby *swingMoby, Moby *bot)
{
    BotState *state;

    if (bot == 0)
        bot = D_L04_00289A14.moby;
    if (!(bot->flags & 1))
        return 0;
    if (GadgetBot_IsInStack__FP4Moby(bot))
        return 0;
    state = bot->state;
    if (bot == D_L04_00289A14.moby)
        return Activate__14GadgetBotSwingP4Moby(&state->playerSwing, swingMoby);
    return Activate__14GadgetBotSwingP4Moby(&state->swing, swingMoby);
}
