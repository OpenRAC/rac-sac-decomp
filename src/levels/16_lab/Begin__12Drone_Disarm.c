/* Begin__12Drone_Disarm -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the drone's armed flag, starts its animation state and plays the
 * animation backwards.
 */

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct DroneState {
    char pad_00[0xF6];
    unsigned char armed;            /* 0xF6 */
} DroneState;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    DroneState *state;              /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} State;

extern void Begin__12PlayAnimTurn(State *self);

void Begin__12Drone_Disarm(State *self)
{
    DroneState *drone = self->machine->moby->state;

    drone->armed = 0;
    Begin__12PlayAnimTurn(self);
    self->machine->moby->anim->speed = -1.0f;
}
