/* HUD_InitHealth__Fv -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes the health HUD element, its bar colour and the health and
 * experience values it shows.
 */

extern char HUD_HealthData[];
extern float HUD_g_CurrentMaxHealth;
extern float HUD_g_CurrentHealth;
extern int HUD_g_minExp;
extern int HUD_g_maxExp;
extern int HUD_g_currentExp;
extern unsigned int gHealthBarColor;
extern int D_L01_0025CD18;
extern void HUD_InitElement__FP22HUD_MainHudElementData(void *r);

void HUD_InitHealth__Fv(void)
{
    HUD_InitElement__FP22HUD_MainHudElementData(HUD_HealthData);
    HUD_g_CurrentMaxHealth = 1.0f;
    HUD_g_CurrentHealth = 0.0f;
    HUD_g_minExp = 0;
    HUD_g_maxExp = 100;
    HUD_g_currentExp = 100;
    gHealthBarColor = 0xFF802020;
    D_L01_0025CD18 = 0;
}
