/* WEAPON_GetCurrWeap__FP6PLAYER -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forward the operation to the existing handler.
 * Returns the data of the current weapon.
 */

struct GadgetData;

extern struct GadgetData *GADGET_GetData__FUi(unsigned int);

struct GadgetData *WEAPON_GetCurrWeap__FP6PLAYER(int argument1)
{
    return GADGET_GetData__FUi((long)*(int *)(argument1 + 0x344));
}
