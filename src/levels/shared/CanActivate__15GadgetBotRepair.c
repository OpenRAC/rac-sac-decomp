/* CanActivate__15GadgetBotRepair -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the bot can start a repair; a repair request without any
 * target is dropped.
 */

typedef struct GadgetBotState {
    char pad_000[0x204];
    int request;                    /* 0x204 */
} GadgetBotState;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBotState *state;          /* 0x58 */
} Moby;

typedef struct GadgetBotContext {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} GadgetBotContext;

typedef struct GadgetBotRepair {
    int unk_00;                     /* 0x00 */
    GadgetBotContext *context;      /* 0x04 */
} GadgetBotRepair;

extern int GadgetBot_CanFindRepairTarget__FP4Moby(Moby *moby);

int CanActivate__15GadgetBotRepair(GadgetBotRepair *self)
{
    Moby *moby = self->context->moby;

    if (moby->state->request != 2)
        return 0;
    if (GadgetBot_CanFindRepairTarget__FP4Moby(moby))
        return 1;
    moby->state->request = 0;
    return 0;
}
