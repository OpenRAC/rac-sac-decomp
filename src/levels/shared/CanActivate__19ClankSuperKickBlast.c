/* Forward the operation to the existing handler. */

extern int GADGET_PlayerHasGadget__FUi(unsigned int);

int CanActivate__19ClankSuperKickBlast(void)
{
    return GADGET_PlayerHasGadget__FUi(0x26);
}
