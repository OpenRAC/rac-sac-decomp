/* Elevator_IsPlayerOn__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the player stands on the elevator or over its button.
 */

typedef struct ElevatorState {
    char pad_00[8];
    struct Moby *button;                    /* 0x08 */
} ElevatorState;

typedef struct Moby {
    char pad_00[0x58];
    ElevatorState *state;                   /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x22C];
    Moby *ground;                           /* 0x22C */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int Button_IsPlayerOverButton__FP4Moby(Moby *button);

int Elevator_IsPlayerOn__FP4Moby(Moby *moby)
{
    ElevatorState *state = moby->state;

    if (g_pActivePlayer->ground == moby
        || (state->button != 0 && Button_IsPlayerOverButton__FP4Moby(state->button)))
        return 1;
    return 0;
}
