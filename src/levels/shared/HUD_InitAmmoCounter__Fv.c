/* HUD_InitAmmoCounter__Fv -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the ammo counter of the HUD and clears what it shows.
 */

typedef struct HUD_MainHudElementData HUD_MainHudElementData;

extern HUD_MainHudElementData HUD_AmmoCounterData;
extern int HUD_g_AmmoCounterIcon;
extern int HUD_g_AmmoCounterAmmount;
extern int HUD_g_AmmoCounterMax;
extern int D_L01_0025CDE0;

extern void HUD_InitElement__FP22HUD_MainHudElementData(HUD_MainHudElementData *element);
extern void HUD_SetAmmoCounterParametricExperience__Ff(float experience);
extern void HUD_ResetAmmoCounterExpBarAnim__Fv(void);

void HUD_InitAmmoCounter__Fv(void)
{
    HUD_InitElement__FP22HUD_MainHudElementData(&HUD_AmmoCounterData);
    HUD_g_AmmoCounterIcon = 0;
    HUD_g_AmmoCounterAmmount = 0;
    HUD_g_AmmoCounterMax = 0;
    HUD_SetAmmoCounterParametricExperience__Ff(-1.0f);
    HUD_ResetAmmoCounterExpBarAnim__Fv();
    D_L01_0025CDE0 = 0;
}
