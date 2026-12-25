/* GLOBALVARS_IsInQuickSelect__FUi -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the gadget is in one of the quick select slots.
 */

extern int GLOBALVARS_FindWhichSlotGadgetIsIn__FUi(unsigned int gadget);

static __inline__ unsigned char IsValidSlot(int slot)
{
    return slot >= 0;
}

int GLOBALVARS_IsInQuickSelect__FUi(unsigned int gadget)
{
    return IsValidSlot(GLOBALVARS_FindWhichSlotGadgetIsIn__FUi(gadget));
}
