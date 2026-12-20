/* GADGET_IsModSellable__FUi -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns nonzero when some owned gadget has a slot that is about to install
 * the given mod and whose slot flag is set; returns 0 otherwise.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GADGET_IsModInstalled__FUiUi.c.
 */

extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern int GADGET_IsModToBeInstalledAtSlot__FUiUiUi(unsigned int gadget, unsigned int mod, unsigned int slot);
extern unsigned char *GADGET_GetData__FUi(unsigned int gadget);

int GADGET_IsModSellable__FUi(unsigned int mod)
{
    unsigned int gadget;
    unsigned int slot;

    for (gadget = 0; gadget < 0x28; gadget++) {
        if (GADGET_PlayerHasGadget__FUi(gadget)) {
            for (slot = 0; slot < 3; slot++) {
                if (!GADGET_IsModInstalled__FUiUi(gadget, mod)) {
                    if (GADGET_IsModToBeInstalledAtSlot__FUiUiUi(gadget, mod, slot))
                        return (GADGET_GetData__FUi(gadget) + slot)[0x6B] != 0;
                }
            }
        }
    }
    return 0;
}
