/* GADGET_GetCurrentPowerLevel__FUi -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns a word of the gadget data of the index, or -1 for an index of 40 or
 * more.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/16_multiplayer_01/LEVEL_16_022C28.c.
 */

extern char *GADGET_GetData__FUi(unsigned int index);

int GADGET_GetCurrentPowerLevel__FUi(unsigned int index)
{
    if (index < 40)
        return *(int *)(GADGET_GetData__FUi(index) + 0x5C);
    return -1;
}
