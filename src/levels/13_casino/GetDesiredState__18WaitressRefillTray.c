/* GetDesiredState__18WaitressRefillTray -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Goes back to the patrol once the tray is full.
 */

typedef struct State State;

typedef struct WaitressState {
    char pad_00[0xA0];
    char patrol[4]; /* 0xA0 */
} WaitressState;

typedef struct Moby {
    char pad_00[0x58];
    WaitressState *state; /* 0x58 */
} Moby;

typedef struct StateContext {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateContext;

typedef struct WaitressRefillTray {
    char pad_00[4];
    StateContext *context; /* 0x04 */
    char pad_08[8];
    unsigned char done; /* 0x10 */
} WaitressRefillTray;

State *GetDesiredState__18WaitressRefillTray(WaitressRefillTray *self)
{
    if (!self->done)
        return (State *)self;
    return (State *)self->context->moby->state->patrol;
}
