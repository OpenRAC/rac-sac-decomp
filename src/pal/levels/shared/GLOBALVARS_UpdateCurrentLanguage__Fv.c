/* GLOBALVARS_UpdateCurrentLanguage__Fv -- 40 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Passes the language in the global variables on to the text database. The European release
 * does not read the language of the console here: it keeps the one the player has chosen.
 */

typedef struct GlobalVars {
    char pad_00[0x3C];
    unsigned int language;      /* 0x3C */
} GlobalVars;

extern struct {
    GlobalVars *vars;
} pGV;

extern void GAMELOCDBASE_UpdateImposeLangSettings__FUi(unsigned int language);

void GLOBALVARS_UpdateCurrentLanguage__Fv(void)
{
    if (pGV.vars != 0) {
        GAMELOCDBASE_UpdateImposeLangSettings__FUi(pGV.vars->language);
    }
}
