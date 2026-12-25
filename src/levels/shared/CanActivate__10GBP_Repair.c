/* CanActivate__10GBP_Repair -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a requested repair can start. The request is dropped when
 * there is no bot to repair.
 */

typedef struct GadgetBot {
    char pad_000[0x204];
    int repairRequest;          /* 0x204 */
} GadgetBot;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBot *bot;             /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} State;

extern int GadgetBot_CanFindRepairTarget__FP4Moby(Moby *moby);

int CanActivate__10GBP_Repair(State *self)
{
    if (self->machine->moby->bot->repairRequest != 2)
        return 0;
    if (GadgetBot_CanFindRepairTarget__FP4Moby(self->machine->moby))
        return 1;
    self->machine->moby->bot->repairRequest = 0;
    return 0;
}
