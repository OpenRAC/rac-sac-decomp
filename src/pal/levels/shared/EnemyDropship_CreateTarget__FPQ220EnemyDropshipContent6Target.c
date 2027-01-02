/* EnemyDropship_CreateTarget__FPQ220EnemyDropshipContent6Target -- 56 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Predicts a valid ground position for the dropship target at the target's
 * position record, then stores the default timer value in the target.
 *
 * Adapted from rac-sac-decomp src/levels/02_timing/Lvl01Timing09_MovieFinishedCB__FPv.c.
 */

extern int EnemyDropship_PredictValidGroundPos__FP4VEC3fT0(int self, float height, int pos);

void EnemyDropship_CreateTarget__FPQ220EnemyDropshipContent6Target(int self)
{
    EnemyDropship_PredictValidGroundPos__FP4VEC3fT0(self, 24.0f, self + 0xC);
    *(int *)(self + 0x40) = 24;
}
