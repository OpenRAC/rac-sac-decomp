/* SCRNMODVENDOR_Exit__Fv -- 96 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Restores the HUD bolt counter and HUDs, requests an autosave when the
 * flag byte is set, stops the HUD sound and releases the map and background
 * resources. The European release no longer holds the power lock for this screen,
 * so nothing is unlocked here.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0D2800.c.
 */

struct GameVars {
    char pad_00[0xEC8];
    int fEC8;              /* 0xEC8: bolt counter amount */
};

extern struct GameVars *pGV;
extern unsigned char D_L01_00266F91;
extern int G_levelId;

extern void HUD_SetBoltCounterAmmount__Fi(int amount);
extern void HUD_ShowAllMainGameHuds__Fv(void);
extern void MEMCARDCLIENT_RequestAutoSave__Fib(int levelId, int flag);
extern void HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void BACKG_TEXTSTREAMER_UnRegisterAllTargets__Fv(void);
extern void GAMEMAP_ReleaseMapBuffers__Fv(void);

void SCRNMODVENDOR_Exit__Fv(void)
{
    HUD_SetBoltCounterAmmount__Fi(pGV->fEC8);
    HUD_ShowAllMainGameHuds__Fv();
    if (D_L01_00266F91 != 0) {
        MEMCARDCLIENT_RequestAutoSave__Fib(G_levelId, 0);
    }
    HUDSOUND_Play__F9eHUDSOUND(7);
    BACKG_TEXTSTREAMER_UnRegisterAllTargets__Fv();
    GAMEMAP_ReleaseMapBuffers__Fv();
}
