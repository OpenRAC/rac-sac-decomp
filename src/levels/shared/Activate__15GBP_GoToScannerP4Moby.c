/* Activate__15GBP_GoToScannerP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes this the active state and remembers the scanner to walk to.
 */

typedef struct Moby Moby;
typedef struct State State;

typedef struct ScannerData {
    char pad_00[0x18];
    Moby *scanner;              /* 0x18 */
} ScannerData;

typedef struct StateMachine {
    State *first;               /* 0x00 */
    State *current;             /* 0x04 */
    State *previous;            /* 0x08 */
    ScannerData *data;          /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

struct State {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
};

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

void Activate__15GBP_GoToScannerP4Moby(State *self, Moby *scanner)
{
    SetActiveState__12StateMachineP5State(self->machine, self);
    self->machine->data->scanner = scanner;
}
