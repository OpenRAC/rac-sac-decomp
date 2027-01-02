/* SCRN_CHOOSELANG_Render__Fv -- 28 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the language choice screen, which only the European release has.
 */

extern void SCRN_CHOOSELANG_LanguageMenuRender__Fv(void);

void SCRN_CHOOSELANG_Render__Fv(void)
{
    SCRN_CHOOSELANG_LanguageMenuRender__Fv();
}
