/* GLOBALVARS_UpdateCurrentLanguage__Fv -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the translated system language in the global variables and passes it
 * on to the text database.
 */

typedef struct GlobalVars {
    char pad_00[0x3C];
    unsigned int language;      /* 0x3C */
} GlobalVars;

extern struct {
    GlobalVars *vars;
} pGV;

extern unsigned int GLOBALVARS_GetTranslatedSystemLanguageSetting__Fv(void);
extern void GAMELOCDBASE_UpdateImposeLangSettings__FUi(unsigned int language);

void GLOBALVARS_UpdateCurrentLanguage__Fv(void)
{
    if (pGV.vars != 0) {
        pGV.vars->language = GLOBALVARS_GetTranslatedSystemLanguageSetting__Fv();
        GAMELOCDBASE_UpdateImposeLangSettings__FUi(pGV.vars->language);
    }
}
