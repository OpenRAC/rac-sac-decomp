/* GADGET_IsModAvailableForGadget__FUiUi -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns 1 if the gadget's mod is to be installed at any of the three slots.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_024BA0.c.
 */

extern int GADGET_IsModToBeInstalledAtSlot__FUiUiUi(unsigned int, unsigned int, unsigned int);

int GADGET_IsModAvailableForGadget__FUiUi(unsigned int gadget, unsigned int mod) {
    unsigned int i;
    for (i = 0; i < 3; i++) {
        if (GADGET_IsModToBeInstalledAtSlot__FUiUiUi(gadget, mod, i)) {
            return 1;
        }
    }
    return 0;
}
