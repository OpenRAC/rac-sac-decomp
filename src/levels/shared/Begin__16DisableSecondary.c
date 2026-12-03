/* Forward the operation to the existing handler. */

extern void SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(void *, unsigned int, unsigned int, unsigned int, float, float);

void Begin__16DisableSecondary(int argument1)
{
    SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff (*(unsigned char **)(*(int *)(argument1 + 4) + 0x10), 0xffff, 0xffff, 0x34, 0.0, 0.1);
}
