/* SCRNSKINSCREEN_CurrentPlayerDummySkinForm__Fv -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the form of the dummy skin object that fits the current player type.
 */

extern int SCRNSKINSCREEN_CurrentPlayerType__Fv(void);

int SCRNSKINSCREEN_CurrentPlayerDummySkinForm__Fv(void)
{
    switch (SCRNSKINSCREEN_CurrentPlayerType__Fv()) {
    case 2:
    case 3:
        return 2;
    case 0:
        return 1;
    case 1:
        return 0;
    default:
        return 4;
    }
}
