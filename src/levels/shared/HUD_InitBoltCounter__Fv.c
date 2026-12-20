/* HUD_InitBoltCounter__Fv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes the bolt counter HUD element and clears its two counters.
 */

extern char HUD_BoltCounterData[];
extern int HUD_g_BoltCounterAmmount;
extern int D_L01_0025CE58;
extern void HUD_InitElement__FP22HUD_MainHudElementData(void *r);

void HUD_InitBoltCounter__Fv(void)
{
    HUD_InitElement__FP22HUD_MainHudElementData(HUD_BoltCounterData);
    HUD_g_BoltCounterAmmount = 0;
    D_L01_0025CE58 = 0;
}
