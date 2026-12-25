/* Update__30Doppleganger_DisguisedTakeDownf -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Swaps the mesh groups of the disguise for the revealed ones late in the takedown,
 * or all at once when the takedown is over, then runs the common takedown update.
 * The three groups swap at the same time, so the time is tested three times.
 */

typedef struct DopplegangerState {
    char pad_00[0x3D];
    unsigned char revealed; /* 0x3D */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x58];
    DopplegangerState *state; /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags; /* 0x74 */
} Moby;

typedef struct TakeDownData {
    char pad_00[0x74];
    unsigned char finished; /* 0x74 */
} TakeDownData;

typedef struct StateMachine {
    char pad_00[0xC];
    TakeDownData *data; /* 0x0C */
    struct Moby *moby; /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} State;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int visible);
extern void Doppleganger_UpdateMeshGroup__FP4Moby(Moby *moby);
extern void Update__13EnemyTakeDownf(State *self, float dt);

static __inline__ void SwapGroup(Moby *moby, float time, float swapTime, int hidden, int shown)
{
    if (time >= swapTime) {
        MOBY_SetGroupVisibilityMask__FPUsUcb(&moby->drawFlags, hidden, 0);
        MOBY_SetGroupVisibilityMask__FPUsUcb(&moby->drawFlags, shown, 1);
    }
}

void Update__30Doppleganger_DisguisedTakeDownf(State *self, float dt)
{
    TakeDownData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    DopplegangerState *state = moby->state;

    if (data->finished && !state->revealed) {
        state->revealed = 1;
        Doppleganger_UpdateMeshGroup__FP4Moby(moby);
    } else {
        float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

        SwapGroup(moby, time, 4.0f, 2, 4);
        SwapGroup(moby, time, 4.0f, 1, 5);
        SwapGroup(moby, time, 4.0f, 0, 3);
    }
    Update__13EnemyTakeDownf(self, dt);
}
