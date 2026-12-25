/* PAUSEMODE_RequestScreenWithNoPreviousScreenTracking__FUi -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Requests a pause screen and, when the request is accepted, flags that the
 * previous screen must not be remembered. Returns 1 when it was accepted.
 */

extern unsigned char D_FE_001448F9;

extern int PAUSEMODE_RequestScreen__FUi(unsigned int screen);

int PAUSEMODE_RequestScreenWithNoPreviousScreenTracking__FUi(unsigned int screen)
{
    if (!PAUSEMODE_RequestScreen__FUi(screen)) {
        return 0;
    }
    D_FE_001448F9 = 1;
    return 1;
}
