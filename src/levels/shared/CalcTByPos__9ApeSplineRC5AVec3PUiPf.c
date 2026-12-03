/* Forward the operation to the existing handler. */

extern unsigned int CalcTByPosSubset__9ApeSplineRC5AVec3UiUiPUiPf(int, unsigned long long, unsigned int, unsigned int, void *, void *);

unsigned int CalcTByPos__9ApeSplineRC5AVec3PUiPf(int argument1, unsigned long long argument2, unsigned int *argument3, float *argument4)
{
    return CalcTByPosSubset__9ApeSplineRC5AVec3UiUiPUiPf (argument1, argument2, 0, *(unsigned short *)(argument1 + 0x22) - 1, argument3, argument4);
}
