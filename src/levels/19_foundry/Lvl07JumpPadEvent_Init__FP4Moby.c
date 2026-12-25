/* Lvl07JumpPadEvent_Init__FP4Moby -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * On the first initialisation, clears the state of the jump pad event and lets
 * its help message be shown again.
 */

typedef struct JumpPadEventState {
    unsigned char started;      /* 0x00 */
} JumpPadEventState;

typedef struct Moby {
    char pad_00[0x58];
    JumpPadEventState *state;   /* 0x58 */
} Moby;

extern unsigned char g_moby_firstInit;
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);

int Lvl07JumpPadEvent_Init__FP4Moby(Moby *self)
{
    JumpPadEventState *state = self->state;

    if (g_moby_firstInit) {
        state->started = 0;
        HUDHELP_ForgetHelpWasShown__Fi(-0x168);
    }
    return 1;
}
