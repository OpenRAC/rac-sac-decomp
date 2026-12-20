/* GADGET_IsSellable__FUi -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether a gadget can be sold: a gadget the player already owns is
 * refused, and for ids below 0x28 the global owned-gadget list is searched.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_024F80.c.
 */

typedef struct GlobalVars {
    char pad00[0x48];        /* 0x00 */
    int gadgetIds[40];       /* 0x48 */
    int gadgetCount;         /* 0xE8 */
} GlobalVars;

extern GlobalVars *pGV;

extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);

int GADGET_IsSellable__FUi(unsigned int id)
{
    unsigned int i;

    if (GADGET_PlayerHasGadget__FUi(id))
        return 0;
    if (id < 0x28) {
        for (i = 0; i < pGV->gadgetCount; i++) {
            if (pGV->gadgetIds[i] == (int)id)
                return 1;
        }
    }
    return 0;
}
