/* GADGET_HasAmmoForSale__FUi -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns 1 when the gadget index is in range and its data definition
 * has a nonzero field at offset 0x3C, otherwise 0.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_025008.c.
 */

typedef struct GadgetDef GADGETDEF_s;

extern GADGETDEF_s *GADGET_GetDataDef__FUi(unsigned int index);

int GADGET_HasAmmoForSale__FUi(unsigned int index)
{
    if (index < 40) {
        GADGETDEF_s *def = GADGET_GetDataDef__FUi(index);
        if (*(int *)((char *)def + 0x3C) != 0)
            return 1;
    }
    return 0;
}
