/* GADGET_IsModInstalled__FUiUi -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the first of the three slots that holds the given mod pending
 * installation and returns whether that slot's flag is set; returns 0 when
 * no slot matches.
 */

extern int GADGET_IsModToBeInstalledAtSlot__FUiUiUi(unsigned int gadget, unsigned int mod, unsigned int slot);
extern unsigned char *GADGET_GetData__FUi(unsigned int gadget);

int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod)
{
    unsigned char *data;
    unsigned int slot;

    for (slot = 0; slot < 3; slot++) {
        if (GADGET_IsModToBeInstalledAtSlot__FUiUiUi(gadget, mod, slot)) {
            data = GADGET_GetData__FUi(gadget);
            return *(slot + data + 0x68) != 0;
        }
    }
    return 0;
}
