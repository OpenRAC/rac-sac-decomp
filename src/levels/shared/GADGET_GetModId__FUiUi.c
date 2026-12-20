/* GADGET_GetModId__FUiUi -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Searches the mod definitions in order and returns the first index whose
 * definition matches the entry in the given owner's slot table, or 0.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_024C18.c.
 */

extern char *GADGET_GetData__FUi(unsigned int index);
extern void *GADGET_GetModDef__FUi(unsigned int index);

unsigned int GADGET_GetModId__FUiUi(unsigned int owner, unsigned int slot)
{
    unsigned int index = 0;
    do {
        void **table = (void **)(GADGET_GetData__FUi(owner) + 0x30);
        void **entry = table + slot;
        void *expected = GADGET_GetModDef__FUi(index);
        if (*entry != expected)
            index++;
        else
            return index;
    } while (index < 0x1F);
    return 0;
}
