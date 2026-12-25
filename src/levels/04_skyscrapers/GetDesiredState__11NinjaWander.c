/* GetDesiredState__11NinjaWander -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Goes on to the next state once the player is inside the trigger of the alert
 * area; until then the ninja keeps wandering.
 */

struct Trigger;

typedef struct State {
    void *vtable;                           /* 0x00 */
} State;

typedef struct AlertParams {
    const struct Trigger *trigger;          /* 0x00 */
} AlertParams;

typedef struct AlertMoby {
    char pad_00[0x54];
    AlertParams *params;                    /* 0x54 */
} AlertMoby;

typedef struct NinjaParams {
    char pad_00[0x34];
    AlertMoby *alertMoby;                   /* 0x34 */
} NinjaParams;

typedef struct NinjaState {
    char pad_00[0xC4];
    State nextState;                        /* 0xC4 */
} NinjaState;

typedef struct Moby {
    char pad_00[0x54];
    NinjaParams *params;                    /* 0x54 */
    NinjaState *state;                      /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *actor;                            /* 0x10 */
} StateMachine;

typedef struct NinjaWander {
    State base;                             /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} NinjaWander;

extern int ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(unsigned int target, const struct Trigger *trigger);

State *GetDesiredState__11NinjaWander(NinjaWander *self)
{
    Moby *moby = self->machine->actor;
    NinjaState *state = moby->state;

    if (ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(0, moby->params->alertMoby->params->trigger)) {
        return &state->nextState;
    }
    return &self->base;
}
