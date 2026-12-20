/* PAUSEMODE_ResetPauseStack__Fv -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the pause-mode screen stack, then clears the two state fields
 * that sit just below the stack object.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0BB420.c.
 */

struct PauseModeState {
    char pad_00[0x24];
    unsigned char flag_24;      /* 0x24 */
    char pad_25[3];
    int count_28;               /* 0x28 */
};

extern char D_FE_00144920[];
extern void Reset__t5Stack2Z18ePAUSEMODE_SCREENSUi8(char *stack);

void PAUSEMODE_ResetPauseStack__Fv(void)
{
    struct PauseModeState *state;

    Reset__t5Stack2Z18ePAUSEMODE_SCREENSUi8(D_FE_00144920);
    state = (struct PauseModeState *)(D_FE_00144920 - 0x40);
    state->flag_24 = 0;
    state->count_28 = 0;
}
