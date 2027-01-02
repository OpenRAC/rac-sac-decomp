/* SCRN_CHOOSELANG_Update__Fv -- 40 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the language choice screen for one frame: advances the pulsing colour of the
 * selected flag, then reads the controller. Only the European release has this screen.
 */

typedef struct tHUDCYCLEFX tHUDCYCLEFX;

extern tHUDCYCLEFX D_PAL_FE_000FC058;

extern void HUDFXCYCLE_Update__FP11tHUDCYCLEFX(tHUDCYCLEFX *cycle);
extern void SCRN_CHOOSELANG_UpdateLanguageScreen__Fv(void);

void SCRN_CHOOSELANG_Update__Fv(void)
{
    HUDFXCYCLE_Update__FP11tHUDCYCLEFX(&D_PAL_FE_000FC058);
    SCRN_CHOOSELANG_UpdateLanguageScreen__Fv();
}
