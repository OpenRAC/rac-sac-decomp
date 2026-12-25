/* PAUSEMODE_DoesScreenRunsInMultiplayer__F18ePAUSEMODE_SCREENS -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a pause screen is one of those shown in multiplayer games.
 */

int PAUSEMODE_DoesScreenRunsInMultiplayer__F18ePAUSEMODE_SCREENS(int screen)
{
    int runs = 0;

    switch (screen) {
    case 3:
    case 5:
    case 6:
    case 7:
        runs = 1;
        break;
    }
    return runs;
}
