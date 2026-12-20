/* GADGET_SetModSellableStatus__FUiUib -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the first of three slots where the mod is due to be installed and,
 * unless the mod is already installed, writes the sellable byte for that
 * slot into the owner's table. Returns 1 when written, 0 otherwise.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_024DE8.c.
 */

extern int GADGET_IsModToBeInstalledAtSlot__FUiUiUi(unsigned int owner, unsigned int item, unsigned int slot);
extern int GADGET_IsModInstalled__FUiUi(unsigned int owner, unsigned int item);
extern unsigned char *GADGET_GetData__FUi(unsigned int owner);

int GADGET_SetModSellableStatus__FUiUib(unsigned int owner, unsigned int item, int sellable)
{
    unsigned int index;
    unsigned char *base;

    for (index = 0; index < 3; index++) {
        if (GADGET_IsModToBeInstalledAtSlot__FUiUiUi(owner, item, index)) {
            if (GADGET_IsModInstalled__FUiUi(owner, item))
                return 0;
            base = GADGET_GetData__FUi(owner);
            base += index;
            base[0x6B] = sellable;
            return 1;
        }
    }
    return 0;
}
