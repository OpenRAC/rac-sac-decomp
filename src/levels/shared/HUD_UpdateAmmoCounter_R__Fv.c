/* HUD_UpdateAmmoCounter_R__Fv -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the second (_R) ammo counter: hides it while it has no icon and advances the
 * experience bar animation, which stops at one.
 */

typedef struct HUD_MainHudElementData {
    int field_00;               /* 0x00 */
    char pad_04[0x8];
    int field_0C;               /* 0x0C */
    char pad_10[0x14];
    float field_24;             /* 0x24 */
} HUD_MainHudElementData;

extern int HUD_g_AmmoCounterIcon_R;
extern HUD_MainHudElementData HUD_AmmoCounterData_R;
extern float D_L01_0025CDDC;
extern float D_L01_0025CDD8;

extern void HUD_HideAmmoCounter_R__FUi(unsigned int param);
extern void HUD_UpdateMainHudElement__FR22HUD_MainHudElementData(HUD_MainHudElementData *data);

void HUD_UpdateAmmoCounter_R__Fv(void)
{
    if (HUD_g_AmmoCounterIcon_R == 0) {
        HUD_HideAmmoCounter_R__FUi(3);
    }
    HUD_UpdateMainHudElement__FR22HUD_MainHudElementData(&HUD_AmmoCounterData_R);
    if (D_L01_0025CDDC >= 0.0f) {
        D_L01_0025CDD8 += HUD_AmmoCounterData_R.field_24;
        if (D_L01_0025CDD8 > 1.0f) {
            D_L01_0025CDD8 = 1.0f;
        }
    }
    HUD_AmmoCounterData_R.field_00 = HUD_AmmoCounterData_R.field_0C;
}
