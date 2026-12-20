/* OperaTicketManager_CalculatePoints__Fib -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the base points unchanged, or scaled by the current verse number
 * plus one when the flag is set.
 */

extern int OperaController_GetCurrentVerse__Fv(void);

int OperaTicketManager_CalculatePoints__Fib(int points, int flag)
{
    if (flag) {
        int verse = OperaController_GetCurrentVerse__Fv();
        points = points + verse * points;
    }
    return points;
}
