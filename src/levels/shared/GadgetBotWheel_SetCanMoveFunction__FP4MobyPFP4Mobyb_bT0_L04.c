/* GadgetBotWheel_SetCanMoveFunction__FP4MobyPFP4Mobyb_bT0 -- 16 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the function that decides whether a wheel can move, and the moby it is
 * called for.
 */

struct Moby;

typedef unsigned char (*CanMoveFn)(struct Moby *moby, int forward);

typedef struct WheelState {
    int unk_00;
    CanMoveFn canMove;              /* 0x04 */
    struct Moby *canMoveMoby;       /* 0x08 */
} WheelState;

typedef struct Moby {
    char pad_00[0x58];
    WheelState *state;              /* 0x58 */
} Moby;

void GadgetBotWheel_SetCanMoveFunction__FP4MobyPFP4Mobyb_bT0(Moby *moby, CanMoveFn canMove, Moby *target)
{
    WheelState *state = moby->state;

    state->canMove = canMove;
    state->canMoveMoby = target;
}
