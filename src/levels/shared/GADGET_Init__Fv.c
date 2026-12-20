/* GADGET_Init__Fv -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes the gadget state for the level: when the lifetime database is
 * already up it only transfers the memcard data, otherwise it marks the
 * database as initialized, applies the hardcore-mode transfer, resets the
 * weapon ammo and experience, and copies the gadget data back to the card.
 */

struct GadgetInitGV {
    int pad_00;               /* 0x00 */
    unsigned int flags;       /* 0x04 */
};

extern struct GadgetInitGV *pGV;
extern unsigned char D_FE_000F4D48;
extern unsigned char G_initHardcoreMode;

extern int GADGET_IsDbaseInitedLifetime__Fv(void);
extern void GLOBALVARS_TransferMemcardDataToGadgetData__Fv(void);
extern void GLOBALVARS_TransferGameGadgetDataToMemcardData__Fv(void);
extern void GADGET_ResetAllWeaponAmmoToRespectiveMax__Fb(int reset_special);
extern void GADGET_ResetAllGadgetExperience__Fv(void);

void GADGET_Init__Fv(void)
{
    if (GADGET_IsDbaseInitedLifetime__Fv() == 0) {
        D_FE_000F4D48 = 1;
        pGV->flags |= 1;
        if (G_initHardcoreMode) {
            G_initHardcoreMode = 0;
            GLOBALVARS_TransferMemcardDataToGadgetData__Fv();
        }
        GADGET_ResetAllWeaponAmmoToRespectiveMax__Fb(1);
        GADGET_ResetAllGadgetExperience__Fv();
        GLOBALVARS_TransferGameGadgetDataToMemcardData__Fv();
    } else {
        D_FE_000F4D48 = 1;
        GLOBALVARS_TransferMemcardDataToGadgetData__Fv();
    }
}
