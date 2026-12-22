/* DanceRoseEvent_MovieFinishedCB__FPv -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * End-of-movie callback of the dance event: goes on to level 8, or to the map
 * when that level is already completed.
 */

extern void UPDATE_ChangeToLevelOrMapIfAlreadyCompleted__Fi(int level);

void DanceRoseEvent_MovieFinishedCB__FPv(void *data)
{
    UPDATE_ChangeToLevelOrMapIfAlreadyCompleted__Fi(8);
}
