/* SCRNVENDOR_Exit__Fv -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the vendor: shows the bolts and the HUD of the game again, saves when
 * something was bought, runs the exit callback and frees the shown item.
 */

typedef struct GlobalVars {
    char pad_000[0xEC8];
    int bolts;                      /* 0xEC8 */
} GlobalVars;

typedef void (*VendorExitCallback)(int argument);

extern GlobalVars *pGV;
extern int G_levelId;
extern unsigned char D_L01_00265E59;
extern VendorExitCallback D_L01_00265E5C;
extern int D_L01_00265E60;

extern void MCPI_PowerUnlock__Fv(void);
extern void HUD_SetBoltCounterAmmount__Fi(int amount);
extern void HUD_ShowAllMainGameHuds__Fv(void);
extern void MEMCARDCLIENT_RequestAutoSave__Fib(int level, int now);
extern void HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void SCRNVENDOR_ReleaseItemGeoInst__Fv(void);

void SCRNVENDOR_Exit__Fv(void)
{
    MCPI_PowerUnlock__Fv();
    HUD_SetBoltCounterAmmount__Fi(pGV->bolts);
    HUD_ShowAllMainGameHuds__Fv();
    if (D_L01_00265E59) {
        MEMCARDCLIENT_RequestAutoSave__Fib(G_levelId, 0);
    }
    HUDSOUND_Play__F9eHUDSOUND(7);
    if (D_L01_00265E5C != 0) {
        D_L01_00265E5C(D_L01_00265E60);
    }
    D_L01_00265E5C = 0;
    D_L01_00265E60 = 0;
    SCRNVENDOR_ReleaseItemGeoInst__Fv();
}
