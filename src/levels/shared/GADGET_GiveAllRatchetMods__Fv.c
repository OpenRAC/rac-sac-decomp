/* GADGET_GiveAllRatchetMods__Fv -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives Ratchet every mod of every weapon, fills their ammunition, and makes him the
 * owner of the last four gadgets.
 */

struct GadgetInfo;
extern struct GadgetInfo *GADGET_IsWeapon__FUi(unsigned int gadget);
extern int GADGET_InstallModBySlot__FUiUi(unsigned int gadget, unsigned int slot);
extern void GADGET_FillAmmo__FUi(unsigned int gadget);

extern int GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(unsigned int gadget,
                                                                           int status,
                                                                           int showMessage);

void GADGET_GiveAllRatchetMods__Fv(void)
{
    unsigned int gadget;

    for (gadget = 2; gadget < 11; gadget++) {
        if (GADGET_IsWeapon__FUi(gadget)) {
            GADGET_InstallModBySlot__FUiUi(gadget, 0);
            GADGET_InstallModBySlot__FUiUi(gadget, 1);
            GADGET_InstallModBySlot__FUiUi(gadget, 2);
            GADGET_InstallModBySlot__FUiUi(gadget, 3);
            GADGET_FillAmmo__FUi(gadget);
        }
    }
    for (gadget = 28; gadget < 32; gadget++)
        GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(gadget, 1, 0);
}
