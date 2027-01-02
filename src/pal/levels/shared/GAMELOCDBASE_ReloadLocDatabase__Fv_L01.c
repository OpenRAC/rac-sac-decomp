/* GAMELOCDBASE_ReloadLocDatabase__Fv -- 172 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Loads the main localisation database again for the saved language and gives it
 * the font colours of the HUD.
 * The help database follows in the same language.
 */

typedef struct GlobalVars {
    char pad_00[0x3C];
    int language;               /* 0x3C */
} GlobalVars;

extern GlobalVars *pGV;
extern char G_MainLocDbase[];
extern char G_HelpLocDbase[];
extern unsigned char g_LocDBaseData[];
extern char D_L01_002BD128[];
extern unsigned int HUD_gFontColorEntry[];

extern void LOCDBASE_Init__FP14tLOCDBASE_DATAPUcPcUi(void *db, unsigned char *data, char *path, unsigned int size);
extern int LOCDBASE_LoadLocalizationDatabase__FP14tLOCDBASE_DATAUcb(void *db, unsigned char language, int flag);
extern void LOCDBASE_CopyColorTable__FP14tLOCDBASE_DATAPUi(void *db, unsigned int *colors);

void GAMELOCDBASE_ReloadLocDatabase__Fv(void)
{
    char *mainDb = G_MainLocDbase;
    char *helpDb = G_HelpLocDbase;
    unsigned int language = 0;

    if (pGV != 0) {
        language = pGV->language;
    }
    LOCDBASE_Init__FP14tLOCDBASE_DATAPUcPcUi(mainDb, g_LocDBaseData, D_L01_002BD128, 0x32C00);
    if (LOCDBASE_LoadLocalizationDatabase__FP14tLOCDBASE_DATAUcb(mainDb, language, 1)) {
        LOCDBASE_CopyColorTable__FP14tLOCDBASE_DATAPUi(mainDb, HUD_gFontColorEntry);
    }
    if (helpDb != 0) {
        LOCDBASE_LoadLocalizationDatabase__FP14tLOCDBASE_DATAUcb(helpDb, language, 0);
    }
}
