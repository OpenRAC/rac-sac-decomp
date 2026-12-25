/* CanActivate__21GadgetBotControlStack -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the bot is the topmost one of a stack that is in mode 2.
 */

typedef struct Moby Moby;

typedef struct BotStack {
    Moby *bots[3];                  /* 0x00 */
    char pad_0C[0x14];
    unsigned char count;            /* 0x20 */
    unsigned char mode;             /* 0x21 */
} BotStack;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct GadgetBotControlStack {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} GadgetBotControlStack;

extern BotStack D_L04_003D26B0;

int CanActivate__21GadgetBotControlStack(GadgetBotControlStack *self)
{
    Moby *moby = self->machine->moby;

    if (D_L04_003D26B0.mode == 2)
        return D_L04_003D26B0.bots[D_L04_003D26B0.count - 1] == moby;
    return 0;
}
