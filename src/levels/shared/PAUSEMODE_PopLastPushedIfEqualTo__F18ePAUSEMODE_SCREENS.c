/* PAUSEMODE_PopLastPushedIfEqualTo__F18ePAUSEMODE_SCREENS -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pops the last pushed pause screen when it equals the given screen, and
 * clears the stack's cached top entry; returns 1 when it popped.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0BB340.c.
 */
extern char D_FE_00144920[];
extern int *PeekLast__t5Stack2Z18ePAUSEMODE_SCREENSUi8(char *stack);
extern void DiscardLast__t5Stack2Z18ePAUSEMODE_SCREENSUi8(char *stack);

int PAUSEMODE_PopLastPushedIfEqualTo__F18ePAUSEMODE_SCREENS(int screen)
{
    char *base;
    int *top;

    base = D_FE_00144920;
    if (*(int *)(base + 0x20) == 0) {
        return 0;
    }
    top = PeekLast__t5Stack2Z18ePAUSEMODE_SCREENSUi8(base);
    if (*top != screen) {
        return 0;
    }
    DiscardLast__t5Stack2Z18ePAUSEMODE_SCREENSUi8(base);
    *(int *)(base - 0x18) = 0;
    return 1;
}
