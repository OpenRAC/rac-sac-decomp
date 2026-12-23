/* Level05UberDoorUnlockLogic_Init__FP4Moby -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the hint countdown, marks the three access hints as already shown
 * and puts the door unlock logic in its active mode.
 */

typedef struct {
    int hintCountdown;        /* 0x00 */
} UnlockLogicState;

typedef struct {
    char pad_00[0x45];
    unsigned char mode;       /* 0x45 */
    unsigned char phase;      /* 0x46 */
    char pad_47[0x11];
    UnlockLogicState *state;  /* 0x58 */
} Moby;

extern int HUDHELP_PretendHelpWasShown__Fi(int id);

int Level05UberDoorUnlockLogic_Init__FP4Moby(Moby *self)
{
    UnlockLogicState *state = self->state;

    state->hintCountdown = 0;
    HUDHELP_PretendHelpWasShown__Fi(-0xF0);
    HUDHELP_PretendHelpWasShown__Fi(-0xED);
    HUDHELP_PretendHelpWasShown__Fi(-0xEE);
    self->phase = 0;
    self->mode = 1;
    return 1;
}
