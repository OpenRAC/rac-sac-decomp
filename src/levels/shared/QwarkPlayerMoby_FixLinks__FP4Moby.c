/* Forward the operation to the existing handler. */

extern unsigned int GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(unsigned int, int, int);

unsigned int QwarkPlayerMoby_FixLinks__FP4Moby(void)
{
    return GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(0x13, 1, 0);
}
