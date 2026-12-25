/* GetDesiredState__15GBP_GoToScanner -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Once the scanning animation has finished, activates the scanner and goes
 * back to the default state; stays in this state until then.
 */

typedef struct Moby Moby;
typedef struct State State;

typedef struct ScannerData {
    char pad_00[0x18];
    Moby *scanner;              /* 0x18 */
} ScannerData;

typedef struct StateMachine {
    char pad_00[0xC];
    ScannerData *data;          /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

struct State {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
};

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *m);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);
extern void GadgetBotScanner_Activate__FP4Moby(Moby *moby);

State *GetDesiredState__15GBP_GoToScanner(State *self)
{
    ScannerData *data = self->machine->data;

    if (MOBY_GetMobyAnim__FPC4Moby(self->machine->moby) == 0x21
        && MOBY_CheckMobyAnimDone__FPC4Mobyb(self->machine->moby, 1)) {
        GadgetBotScanner_Activate__FP4Moby(data->scanner);
        return GetDesiredStateDefault__12StateMachine(self->machine);
    }
    return self;
}
