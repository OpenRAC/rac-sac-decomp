/* HUD_InitAmmoCounter_R__Fv -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the right ammo counter of the HUD and clears what it shows.
 */

typedef struct HUD_MainHudElementData HUD_MainHudElementData;

extern HUD_MainHudElementData HUD_AmmoCounterData_R;
extern int HUD_g_AmmoCounterIcon_R;
extern int HUD_g_AmmoCounterAmmount_R;
extern int HUD_g_AmmoCounterMax_R;
extern int D_L01_0025CDE4;

extern void HUD_InitElement__FP22HUD_MainHudElementData(HUD_MainHudElementData *element);
extern void HUD_SetAmmoCounterParametricExperience_R__Ff(float experience);
extern void HUD_ResetAmmoCounterExpBarAnim_R__Fv(void);

void HUD_InitAmmoCounter_R__Fv(void)
{
    HUD_InitElement__FP22HUD_MainHudElementData(&HUD_AmmoCounterData_R);
    HUD_g_AmmoCounterIcon_R = 0;
    HUD_g_AmmoCounterAmmount_R = 0;
    HUD_g_AmmoCounterMax_R = 0;
    HUD_SetAmmoCounterParametricExperience_R__Ff(-1.0f);
    HUD_ResetAmmoCounterExpBarAnim_R__Fv();
    D_L01_0025CDE4 = 0;
}
