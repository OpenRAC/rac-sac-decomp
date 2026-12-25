/* TimedButtonController_GetCurrentSegmentId__Fv -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the number of the rhythm segment that belongs to the current level,
 * or -1 when the level has none.
 */

extern int G_levelId;

unsigned int TimedButtonController_GetCurrentSegmentId__Fv(void)
{
    if (G_levelId == 2) {
        return 0;
    }
    if (G_levelId == 7) {
        return 1;
    }
    if (G_levelId == 15) {
        return 2;
    }
    return -1;
}
