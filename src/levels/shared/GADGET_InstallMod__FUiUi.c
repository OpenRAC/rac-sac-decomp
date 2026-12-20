/* GADGET_InstallMod__FUiUi -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for a free slot among the three gadget mod slots that the mod should
 * be installed into; on the first match it marks that slot in the gadget data.
 */

extern int GADGET_IsModToBeInstalledAtSlot__FUiUiUi(unsigned int gadget, unsigned int mod, unsigned int slot);
extern unsigned char *GADGET_GetData__FUi(unsigned int gadget);

int GADGET_InstallMod__FUiUi(unsigned int gadget, unsigned int mod)
{
    unsigned int slot;

    for (slot = 0; slot < 3; slot++) {
        if (GADGET_IsModToBeInstalledAtSlot__FUiUiUi(gadget, mod, slot)) {
            unsigned char *data = GADGET_GetData__FUi(gadget);
            data += slot;
            data[0x68] = 1;
            return 1;
        }
    }

    return 0;
}
