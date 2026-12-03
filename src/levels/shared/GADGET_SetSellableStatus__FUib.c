extern unsigned int GLOBALVARS_RecordGadgetOrder__FUi(unsigned int gadget);
extern unsigned int GLOBALVARS_RemoveGadgetFromOrder__FUi(unsigned int gadget);

int GADGET_SetSellableStatus__FUib(unsigned int gadget, int sellable)
{
    if (gadget < 0x28) {
        if (sellable != 0) {
            GLOBALVARS_RecordGadgetOrder__FUi(gadget);
            return 1;
        }
        GLOBALVARS_RemoveGadgetFromOrder__FUi(gadget);
        return 1;
    }
    return 0;
}
