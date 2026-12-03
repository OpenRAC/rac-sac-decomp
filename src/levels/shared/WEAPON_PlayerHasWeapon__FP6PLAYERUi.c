/* Forward the operation to the existing handler. */

extern int GADGET_PlayerHasGadget__FUi(unsigned int);

int WEAPON_PlayerHasWeapon__FP6PLAYERUi(unsigned long long argument1, unsigned int argument2)
{
    return GADGET_PlayerHasGadget__FUi(argument2);
}
