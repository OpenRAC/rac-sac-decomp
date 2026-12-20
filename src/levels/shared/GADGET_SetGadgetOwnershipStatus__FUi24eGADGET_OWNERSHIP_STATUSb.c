/* GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Records a gadget's ownership status and updates its sellable and quick-select
 * state for the status; returns 0 for an out-of-range gadget id.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_025120.c.
 */

typedef struct GadgetData {
    char pad_00[0x70];
    int ownership_70;           /* 0x70 */
} GadgetData;

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void GADGET_SetSellableStatus__FUib(unsigned int gadget, int sellable);
extern void GLOBALVARS_AddQuickSelect__FUi(unsigned int gadget);
extern void GLOBALVARS_RemoveQuickSelect__FUi(unsigned int gadget);

int GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(unsigned int gadget, int status, int flag)
{
    if (gadget < 0x28) {
        GADGET_GetData__FUi(gadget)->ownership_70 = status;
        switch (status) {
        case 0:
        case 2:
            GLOBALVARS_RemoveQuickSelect__FUi(gadget);
            break;
        case 1:
            GADGET_SetSellableStatus__FUib(gadget, 1);
            if (flag)
                GLOBALVARS_AddQuickSelect__FUi(gadget);
            break;
        }
        return 1;
    }
    return 0;
}
