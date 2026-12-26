/* GADGET_GiveAllRatchetWeapons__Fv -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the weapon gadget ids from 2 to 10; for each weapon it sets the
 * ownership status (quick-select members are not flagged) and fills its ammo.
 */

struct GadgetInfo;
extern struct GadgetInfo *GADGET_IsWeapon__FUi(unsigned int id);
extern unsigned char GLOBALVARS_IsInQuickSelect__FUi(unsigned int id);
extern void GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(unsigned int id, int status, unsigned char flag);
extern void GADGET_FillAmmo__FUi(unsigned int id);

void GADGET_GiveAllRatchetWeapons__Fv(void)
{
    unsigned int id;

    for (id = 2; id < 11; id++) {
        if (GADGET_IsWeapon__FUi(id)) {
            GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(id, 1,
                GLOBALVARS_IsInQuickSelect__FUi(id) ^ 1);
            GADGET_FillAmmo__FUi(id);
        }
    }
}
