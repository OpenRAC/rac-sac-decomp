/* Update__19RoboRatchetSuitWaitf -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards the update to the owner's circle-strafe handler.
 *
 * Adapted from src/levels/10_carnival/GetDesiredState__17KingpinState_Idle.c
 * of this repository: the two bodies are identical byte for byte, and
 * the retail symbol, the retail callee and the retail globals are kept.
 */

extern int RoboRatchet_UpdateCircleStrafe__FP4Moby(int);

int Update__19RoboRatchetSuitWaitf(int argument1)
{
    return RoboRatchet_UpdateCircleStrafe__FP4Moby(*(int *)(*(int *)(argument1 + 4) + 0x10));
}
