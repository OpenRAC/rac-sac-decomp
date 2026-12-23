/* Lvl05CardGameController_MovieFinishedCB__FPv -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Changes to level 16, or to the map if it is already completed.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_035A10.c.
 */

extern void UPDATE_ChangeToLevelOrMapIfAlreadyCompleted__Fi(int value);

void Lvl05CardGameController_MovieFinishedCB__FPv(void) {
    UPDATE_ChangeToLevelOrMapIfAlreadyCompleted__Fi(16);
}
