/* GAMELOCDBASE_ReloadLocDatabase__Fv -- 132 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Loads the main localisation database again for the saved language and gives it
 * the font colours of the HUD.
 */

typedef struct GlobalVars {
    char pad_00[0x3C];
    int language;               /* 0x3C */
} GlobalVars;

extern GlobalVars *pGV;
extern char G_MainLocDbase[];
extern unsigned char g_LocDBaseData[];
extern char D_FE_00126CF8[];
extern unsigned int HUD_gFontColorEntry[];

extern void LOCDBASE_Init__FP14tLOCDBASE_DATAPUcPcUi(void *db, unsigned char *data, char *path, unsigned int size);
extern int LOCDBASE_LoadLocalizationDatabase__FP14tLOCDBASE_DATAUcb(void *db, unsigned char language, int flag);
extern void LOCDBASE_CopyColorTable__FP14tLOCDBASE_DATAPUi(void *db, unsigned int *colors);

void GAMELOCDBASE_ReloadLocDatabase__Fv(void)
{
    char *mainDb = G_MainLocDbase;
    unsigned int language = 0;

    if (pGV != 0) {
        language = pGV->language;
    }
    LOCDBASE_Init__FP14tLOCDBASE_DATAPUcPcUi(mainDb, g_LocDBaseData, D_FE_00126CF8, 0x32C00);
    if (LOCDBASE_LoadLocalizationDatabase__FP14tLOCDBASE_DATAUcb(mainDb, language, 1)) {
        LOCDBASE_CopyColorTable__FP14tLOCDBASE_DATAPUi(mainDb, HUD_gFontColorEntry);
    }
}
