/* Forward the operation to the existing handler. */

extern void FinalBossAnim_Blend__FP13FinalBossAnimP4MobyUi(int, unsigned int, unsigned long long);

void RoboRatchet_NotifyRepairComplete__FP4Moby(int argument1)
{
    FinalBossAnim_Blend__FP13FinalBossAnimP4MobyUi(*(int *)(argument1 + 0x58) + 0x58, argument1, 0);
}
