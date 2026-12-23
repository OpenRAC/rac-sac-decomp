/* CanReturnToGame__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the last kind of pause lets the player go back to the game.
 */

extern int PAUSEMODE_GetLastPauseType__Fv(void);

int CanReturnToGame__Fv(void)
{
    int type = PAUSEMODE_GetLastPauseType__Fv();

    if (type == 0x23) {
        return 0;
    }
    if (type == 0x24) {
        return 0;
    }
    return type != 0x26;
}
