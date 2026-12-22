/* Update__10LaserSweepf -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards the movement update of the laser sweep's owner.
 *
 * Adapted from src/levels/30_boss/Update__8SuitWaitf.c
 * of this repository: the two bodies are identical byte for byte, and
 * the retail symbol, the retail callee and the retail globals are kept.
 */

extern void Nefarious_UpdateMovement__FP4Mobyb(unsigned long long, int);

void Update__10LaserSweepf(int argument1)
{
    Nefarious_UpdateMovement__FP4Mobyb((long)*(int *)(*(int *)(argument1 + 4) + 0x10), 0);
}
