/* GetDesiredState__25HenchbotGondola_OnCarrier -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the context itself unless the carrier mode at offset 0x14 of the
 * owner's sub-object equals 4, in which case the gondola handler decides.
 *
 * Adapted from rac-sac-decomp src/levels/01_museum/Timestep__23AlertMoveToValidFirePosf.c.
 */

extern int HenchbotGondola_GetDesiredState__FP4Moby(int);

int GetDesiredState__25HenchbotGondola_OnCarrier(int self)
{
    int actor;
    int owner;

    actor = *(int *)(self + 4);
    owner = *(int *)(actor + 0xC);
    return *(int *)(owner + 0x14) != 4
        ? self
        : HenchbotGondola_GetDesiredState__FP4Moby(*(int *)(actor + 0x10));
}
