/* SCRN_CHOOSELANG_ReloadLocDatabase__Fv -- 44 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Loads the texts of the language that was just chosen and passes the language on to the
 * text database. Only the European release has this function.
 */

typedef struct GlobalVars {
    char pad_00[0x3C];
    unsigned int language;      /* 0x3C */
} GlobalVars;

extern GlobalVars *pGV;

extern void GAMELOCDBASE_ReloadLocDatabase__Fv(void);
extern void GAMELOCDBASE_UpdateImposeLangSettings__FUi(unsigned int language);

void SCRN_CHOOSELANG_ReloadLocDatabase__Fv(void)
{
    GAMELOCDBASE_ReloadLocDatabase__Fv();
    GAMELOCDBASE_UpdateImposeLangSettings__FUi(pGV->language);
}
