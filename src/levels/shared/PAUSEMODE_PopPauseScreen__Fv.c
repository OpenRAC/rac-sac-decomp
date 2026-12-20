/* PAUSEMODE_PopPauseScreen__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the pause state block has an entry pending, pops the top screen from
 * its stack, requests it, and returns it; otherwise returns 0.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0BB2F0.c.
 */

extern char D_FE_00144920[];
extern int Pop__t5Stack2Z18ePAUSEMODE_SCREENSUi8P18ePAUSEMODE_SCREENS(void *list, int *output);
extern void PAUSEMODE_RequestScreen__FUi(unsigned int screen);

int PAUSEMODE_PopPauseScreen__Fv(void)
{
    char *base;
    int screen;

    base = D_FE_00144920;
    if (*(int *)(base + 0x20) != 0) {
        Pop__t5Stack2Z18ePAUSEMODE_SCREENSUi8P18ePAUSEMODE_SCREENS(base, &screen);
        *(int *)(base - 0x18) = screen;
        PAUSEMODE_RequestScreen__FUi(screen);
        return screen;
    }
    return 0;
}
