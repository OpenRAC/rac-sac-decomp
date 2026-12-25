/* GetDesiredState__4Wait -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the state that follows the wait: one at once when its flag is clear,
 * otherwise one of two, by the value of field_D8, when the wait has run out.
 */

typedef struct State State;

typedef struct KingpinState {
    char pad_00[0x8];
    char state_08[0xC];     /* 0x08 */
    char state_14[0x24];    /* 0x14 */
    char state_38[0x9C];    /* 0x38 */
    unsigned char field_D4; /* 0xD4 */
    char pad_D5[3];
    int field_D8;           /* 0xD8 */
} KingpinState;

typedef struct Moby {
    char pad_00[0x58];
    KingpinState *state; /* 0x58 */
} Moby;

typedef struct WaitData {
    int frames;   /* 0x0 */
    int duration; /* 0x4 */
} WaitData;

typedef struct StateContext {
    char pad_00[0xC];
    WaitData *data; /* 0x0C */
    Moby *moby;     /* 0x10 */
} StateContext;

typedef struct Wait {
    char pad_00[4];
    StateContext *context; /* 0x4 */
} Wait;

State *GetDesiredState__4Wait(Wait *self)
{
    StateContext *context = self->context;
    KingpinState *state = context->moby->state;
    WaitData *data = context->data;

    if (!state->field_D4)
        return (State *)state->state_38;
    if (data->frames > data->duration) {
        if (state->field_D8 < 3)
            return (State *)state->state_14;
        return (State *)state->state_08;
    }
    return (State *)self;
}
