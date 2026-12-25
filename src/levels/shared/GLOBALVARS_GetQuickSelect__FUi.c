/* GLOBALVARS_GetQuickSelect__FUi -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the gadget in a quick select slot of the global variables, or -1 for
 * a slot out of range.
 */

typedef struct GlobalVars {
    char pad_00[0x48];
    int quickSelect[8];                     /* 0x48 */
} GlobalVars;

extern GlobalVars *pGV;

int GLOBALVARS_GetQuickSelect__FUi(unsigned int slot)
{
    if (slot < 8) {
        return pGV->quickSelect[slot];
    }
    return -1;
}
