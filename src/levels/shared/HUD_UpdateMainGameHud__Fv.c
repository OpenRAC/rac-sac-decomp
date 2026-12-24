/* HUD_UpdateMainGameHud__Fv -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates every part of the in-game HUD once per frame. The bolt counter
 * gets the current number of bolts first.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_01B730.c.
 */

typedef struct GlobalVars {
    char pad_00[0xEC8];
    int bolts; /* 0xEC8 */
} GlobalVars;

extern GlobalVars *pGV;

extern void HUD_UpdateHealthHudLifeBar__Fv(void);
extern void HUD_UpdateAmmoCounterExperienceBar__Fv(void);
extern void HUD_UpdateAmmoCounterExperienceBar_R__Fv(void);
extern void HUD_SetBoltCounterAmmount__Fi(int amount);
extern void HUD_UpdateBoltCounter__Fv(void);
extern void HUD_UpdateAmmoCounter__Fv(void);
extern void HUD_UpdateAmmoCounter_R__Fv(void);
extern void HUD_UpdateHealth__Fv(void);
extern void HUD_UpdateOneLiner__Fv(void);
extern void HUD_UpdateForcedModeCounter__Fv(void);

void HUD_UpdateMainGameHud__Fv(void)
{
    HUD_UpdateHealthHudLifeBar__Fv();
    HUD_UpdateAmmoCounterExperienceBar__Fv();
    HUD_UpdateAmmoCounterExperienceBar_R__Fv();
    HUD_SetBoltCounterAmmount__Fi(pGV->bolts);
    HUD_UpdateBoltCounter__Fv();
    HUD_UpdateAmmoCounter__Fv();
    HUD_UpdateAmmoCounter_R__Fv();
    HUD_UpdateHealth__Fv();
    HUD_UpdateOneLiner__Fv();
    HUD_UpdateForcedModeCounter__Fv();
}
