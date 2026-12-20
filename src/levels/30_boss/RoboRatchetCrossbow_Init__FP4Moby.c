/* RoboRatchetCrossbow_Init__FP4Moby -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Snaps the crossbow moby to its first animation and marks its state byte.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_16A1C8.c.
 */

struct Moby;

extern void MOBY_SnapMobyAnim__FP4MobyUif(struct Moby *moby, unsigned int anim, float frame);

int RoboRatchetCrossbow_Init__FP4Moby(struct Moby *moby)
{
    MOBY_SnapMobyAnim__FP4MobyUif(moby, 1, 0.0f);
    ((unsigned char *) moby)[0x45] = 1;
    return 1;
}
