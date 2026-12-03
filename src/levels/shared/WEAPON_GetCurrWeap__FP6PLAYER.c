/* Forward the operation to the existing handler. */

extern int GADGET_GetData__FUi(unsigned int);

void WEAPON_GetCurrWeap__FP6PLAYER(int argument1)
{
    GADGET_GetData__FUi((long)*(int *)(argument1 + 0x344));
}
