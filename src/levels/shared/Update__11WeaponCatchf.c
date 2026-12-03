/* Forward the operation to the existing handler. */

extern void SECANIM_EnablebRightArmSecEnabled__FP6PLAYER(int);

void Update__11WeaponCatchf(int argument1)
{
    SECANIM_EnablebRightArmSecEnabled__FP6PLAYER(*(int *)(*(int *)(argument1 + 4) + 0x10));
}
