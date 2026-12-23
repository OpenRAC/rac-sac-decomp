/* GetDesiredState__10JumpToSuit -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the jump until it has finished, then asks for the state that fights
 * from the suit.
 */

typedef struct State {
    void *vtable;               /* 0x00 */
    struct StateContext *context; /* 0x04 */
} State;

typedef struct FightState {
    char pad_00[8];
    State fight;                /* 0x08 */
} FightState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;        /* 0x46 */
    char pad_47[0x11];
    FightState *state;          /* 0x58 */
} Moby;

typedef struct JumpData {
    char pad_00[0x1C];
    float progress;             /* 0x1C */
} JumpData;

typedef struct StateContext {
    char pad_00[0xC];
    JumpData *data;             /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateContext;

State *GetDesiredState__10JumpToSuit(State *self)
{
    Moby *moby = self->context->moby;
    JumpData *data = self->context->data;
    FightState *state = moby->state;

    moby->phase = 0;
    if (data->progress >= 1.0f) {
        return &state->fight;
    }
    return self;
}
