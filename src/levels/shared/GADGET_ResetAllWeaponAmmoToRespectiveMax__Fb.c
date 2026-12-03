extern void GADGET_ResetAllRatchetWeaponAmmoToRespectiveMax__Fv(void);
extern void GADGET_ResetAllClankWeaponAmmoToRespectiveMax__Fb(int reset_special);
extern void GADGET_ResetAllQwarkWeaponAmmoToRespectiveMax__Fb(int reset_special);

void GADGET_ResetAllWeaponAmmoToRespectiveMax__Fb(int reset_special)
{
    GADGET_ResetAllRatchetWeaponAmmoToRespectiveMax__Fv();
    GADGET_ResetAllClankWeaponAmmoToRespectiveMax__Fb(reset_special);
    GADGET_ResetAllQwarkWeaponAmmoToRespectiveMax__Fb(reset_special);
}
