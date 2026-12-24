/* GetDesiredState__7Mounted -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the state that follows riding: a phase set on the rider picks its state, and so
 * does flag 8 of the current suit, which is only looked at while a global flag is clear.
 * Otherwise the rider stays mounted; as in the retail code, that result is set separately
 * when the global flag is set and when the suit gives no other state.
 */

typedef struct State {
    int field_00;
    struct StateMachine *machine;   /* 0x04 */
    int field_08;
} State;

typedef struct RiderContent {
    char pad_00[0x14];
    State phase1State;              /* 0x14 */
    State phase2State;              /* 0x20 */
    char pad_2C[0x30];
    State suitFlagState;            /* 0x5C */
} RiderContent;

typedef struct RiderParams {
    char pad_00[0x38];
    struct Moby *controller;        /* 0x38 */
} RiderParams;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    RiderParams *params;            /* 0x54 */
    RiderContent *content;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

extern unsigned char D_L30_0025D8B0;

extern void FinalBossFightController_PlacePlayerForRushSequence__FP4Moby(Moby *controller);
extern Moby *FinalBossFightController_GetCurrentSuit__FP4Moby(Moby *controller);

State *GetDesiredState__7Mounted(State *self)
{
    Moby *moby = self->machine->moby;
    RiderContent *content = moby->content;
    RiderParams *params = moby->params;

    if (moby->phase == 2) {
        FinalBossFightController_PlacePlayerForRushSequence__FP4Moby(params->controller);
        moby->phase = 0;
        return &content->phase2State;
    }
    if (moby->phase == 1) {
        moby->phase = 0;
        return &content->phase1State;
    }
    if (!D_L30_0025D8B0) {
        Moby *suit = FinalBossFightController_GetCurrentSuit__FP4Moby(params->controller);

        if (suit != 0 && (suit->flags & 8))
            return &content->suitFlagState;
        return self;
    }
    return self;
}
