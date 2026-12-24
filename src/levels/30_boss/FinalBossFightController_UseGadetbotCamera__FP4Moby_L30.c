/* FinalBossFightController_UseGadetbotCamera__FP4Moby -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Uses the gadgetbot camera on the attached robot when the boss controller's
 * sub-object is in state 2; otherwise returns zero.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Update__15AlertAttackWaitf.c.
 */

extern int RoboRatchet_UseGadgebotCamera__FP4Moby(int a0);

int FinalBossFightController_UseGadetbotCamera__FP4Moby(int self)
{
    int sub;
    int robot;

    sub = *(int *)(self + 0x58);
    robot = *(int *)(self + 0x54);
    if (*(int *)(sub + 4) == 2) {
        return RoboRatchet_UseGadgebotCamera__FP4Moby(*(int *)(robot + 0xC));
    }
    return 0;
}
