/* FE.REL 0x00C248, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x00C250 (72 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

extern void GLOBALVARS_RecordGadgetOrder__FUi(unsigned int gadget);
extern void GLOBALVARS_RemoveGadgetFromOrder__FUi(unsigned int gadget);

int GADGET_SetSellableStatus__FUib(unsigned int gadget, int sellable)
{
    if (gadget >= 0x28)
        return 0;

    if (sellable)
        GLOBALVARS_RecordGadgetOrder__FUi(gadget);
    else
        GLOBALVARS_RemoveGadgetFromOrder__FUi(gadget);
    return 1;
}
