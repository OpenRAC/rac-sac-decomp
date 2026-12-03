/* Forward the operation to the existing handler. */

extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(void *, void *, unsigned int, int, int);

void MOBY_GetBoneToWorldMatrixFromComponents__FPC4MobyP7MATRIX4Ui(float *argument1, unsigned int *argument2, unsigned int argument3)
{
    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(argument1, argument2, argument3, 1, 0);
}
