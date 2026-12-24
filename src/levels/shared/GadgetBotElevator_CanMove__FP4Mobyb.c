/* GadgetBotElevator_CanMove__FP4Mobyb -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the elevator has room left to move up to its full height or,
 * for the other direction, down to the ground.
 */

typedef struct ElevatorParams {
    float height;                   /* 0x00 */
} ElevatorParams;

typedef struct ElevatorState {
    char pad_00[8];
    float height;                   /* 0x08 */
} ElevatorState;

typedef struct Moby {
    char pad_00[0x54];
    ElevatorParams *params;         /* 0x54 */
    ElevatorState *state;           /* 0x58 */
} Moby;

int GadgetBotElevator_CanMove__FP4Mobyb(Moby *self, int up)
{
    ElevatorParams *params = self->params;
    ElevatorState *state = self->state;

    if (up)
        return state->height < params->height;
    return state->height > 0.0f;
}
