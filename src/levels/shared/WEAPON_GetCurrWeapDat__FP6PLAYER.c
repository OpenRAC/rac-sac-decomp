/* Forward the operation to the existing handler. */

extern int GADGET_GetData__FUi(unsigned int);

int WEAPON_GetCurrWeapDat__FP6PLAYER(int argument1)
{
    return GADGET_GetData__FUi((long)*(int *)(argument1 + 0x344));
}
