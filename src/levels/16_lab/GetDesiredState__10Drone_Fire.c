/* GetDesiredState__10Drone_Fire -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the firing state until it is finished, then asks the strafe
 * controller which state follows.
 */

typedef struct StrafeController {
    char pad_00[4];
} StrafeController;

typedef struct DroneState {
    char pad_00[0x22C];
    StrafeController strafe;        /* 0x22C */
} DroneState;

typedef struct Moby {
    char pad_00[0x58];
    DroneState *state;              /* 0x58 */
} Moby;

typedef struct StateStatus {
    char pad_00[0xC];
    unsigned char finished;         /* 0x0C */
} StateStatus;

typedef struct StateMachine {
    char pad_00[0xC];
    StateStatus *status;            /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} State;

extern State *GetFireEndSubState__16StrafeController(StrafeController *self);

State *GetDesiredState__10Drone_Fire(State *self)
{
    StateMachine *machine = self->machine;

    if (machine->status->finished == 0)
        return self;
    return GetFireEndSubState__16StrafeController(&machine->moby->state->strafe);
}
