/* GU_UpdateWeaponInfo__FP6PLAYERUi -- 176 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Refreshes the weapon mesh group, builds the weapon name line and shows it
 * as a one-liner on the HUD.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_015CE0.c.
 */
extern void WEAPON_RefreshWeaponMeshGroupIfCurrentWeapon__FP6PLAYERUi(struct PLAYER *p, unsigned int idx);
extern int GADGET_GetCurrentPowerLevel__FUi(unsigned int idx);
extern void WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi(struct PLAYER *p, char *buf, unsigned int idx, int power, int flag, unsigned int len);
extern int GADGET_IsTransformed__FUi(unsigned int idx);
extern char *GetStr__Fi(int id);
extern int sprintf();
extern char D_L01_0031A7B0[];
extern void HUD_ShowOneLiner__FPCcbi(const char *s, int b, int t);

void GU_UpdateWeaponInfo__FP6PLAYERUi(struct PLAYER *p, unsigned int idx)
{
    char buf[0x40];

    WEAPON_RefreshWeaponMeshGroupIfCurrentWeapon__FP6PLAYERUi(p, idx);
    WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi(p, buf, idx, GADGET_GetCurrentPowerLevel__FUi(idx), 0, 0x40);
    if (GADGET_IsTransformed__FUi(idx)) {
        sprintf(D_L01_0031A7B0, GetStr__Fi(0x732), buf);
    } else {
        sprintf(D_L01_0031A7B0, GetStr__Fi(0x731), buf);
    }
    HUD_ShowOneLiner__FPCcbi(D_L01_0031A7B0, 0, 0x4B);
}
