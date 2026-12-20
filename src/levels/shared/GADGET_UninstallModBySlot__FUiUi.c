/* GADGET_UninstallModBySlot__FUiUi -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scans mod indices 1 through 0x1E for the given slot and uninstalls the first
 * mod that is due to be uninstalled there. Returns the uninstall result, or 0
 * if no mod matched.
 */

extern int GADGET_IsModToBeInstalledAtSlot__FUiUiUi(unsigned int slot, unsigned int mod, unsigned int arg);
extern int GADGET_UninstallMod__FUiUi(unsigned int slot, unsigned int mod);

int GADGET_UninstallModBySlot__FUiUi(unsigned int slot, unsigned int arg)
{
    unsigned int mod;

    for (mod = 1; mod < 0x1F; mod++) {
        if (GADGET_IsModToBeInstalledAtSlot__FUiUiUi(slot, mod, arg)) {
            return GADGET_UninstallMod__FUiUi(slot, mod);
        }
    }
    return 0;
}
