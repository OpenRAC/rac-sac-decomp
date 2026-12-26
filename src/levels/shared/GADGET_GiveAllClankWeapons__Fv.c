/* GADGET_GiveAllClankWeapons__Fv -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the player every Clank weapon with full ammo (those already in the
 * quick select are not flagged), then every Clank gadget and item.
 */

struct GadgetInfo;
extern struct GadgetInfo *GADGET_IsWeapon__FUi(unsigned int id);
extern struct GadgetInfo *GADGET_IsGadget__FUi(unsigned int id);
extern struct GadgetInfo *GADGET_IsItem__FUi(unsigned int id);
extern unsigned char GLOBALVARS_IsInQuickSelect__FUi(unsigned int id);
extern void GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(unsigned int id, int status, unsigned char flag);
extern void GADGET_FillAmmo__FUi(unsigned int id);

void GADGET_GiveAllClankWeapons__Fv(void)
{
    unsigned int id;

    for (id = 0xB; id < 0x13; id++) {
        if (GADGET_IsWeapon__FUi(id)) {
            GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(id, 1,
                GLOBALVARS_IsInQuickSelect__FUi(id) ^ 1);
            GADGET_FillAmmo__FUi(id);
        }
    }
    for (id = 0x18; id < 0x1B; id++) {
        if (GADGET_IsGadget__FUi(id)) {
            GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(id, 1, 1);
        }
    }
    for (id = 0x20; id < 0x28; id++) {
        if (GADGET_IsItem__FUi(id)) {
            GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(id, 1, 1);
        }
    }
}
