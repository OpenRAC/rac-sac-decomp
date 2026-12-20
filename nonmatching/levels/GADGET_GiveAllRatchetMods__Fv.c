/* GADGET_GiveAllRatchetMods__Fv -- 156 bytes. FE.REL 0x00B510 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x82; 2 of 39 words differ.
 * Everything matches except the second loop's bound test, where the
 * compiled code uses a different temporary for the set-if-less result than
 * retail. Mismatch class: register allocation of a loop compare temporary.
 *
 * Installs all four mods on each weapon gadget slot in a range, refills
 * their ammo, then marks the upper gadget range as owned.
 *
 * Reopen with the second loop written as a distinct counter variable or
 * with a different bound form (such as a not-equal test) so the compare
 * temporary is not the one reused from the first loop.
 */
extern int GADGET_IsWeapon__FUi(unsigned int id);
extern void GADGET_InstallModBySlot__FUiUi(unsigned int id, unsigned int slot);
extern void GADGET_FillAmmo__FUi(unsigned int id);
extern void GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(unsigned int id, int status, int flag);

void GADGET_GiveAllRatchetMods__Fv(void)
{
    unsigned int i;

    for (i = 2; i < 0xB; i++) {
        if (GADGET_IsWeapon__FUi(i)) {
            GADGET_InstallModBySlot__FUiUi(i, 0);
            GADGET_InstallModBySlot__FUiUi(i, 1);
            GADGET_InstallModBySlot__FUiUi(i, 2);
            GADGET_InstallModBySlot__FUiUi(i, 3);
            GADGET_FillAmmo__FUi(i);
        }
    }
    for (i = 0x1C; i < 0x20; i++) {
        GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(i, 1, 0);
    }
}
