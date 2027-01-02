/* LEVEL_PostLoadLevelInit__Fv -- 352 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the post-load start-up: brings up the HUD, loads the main and help
 * localisation databases for the saved language, then runs the per-system
 * post-init hooks, the weapon level-up countdown and the memory card setup.
 */

typedef struct {
    char pad_00[0x3C];
    int lang_3C;                /* 0x3C */
} GVState;

typedef struct {
    char pad_00[0x60];
    int f60;                    /* 0x60 */
} GadgetState;

extern struct PLAYER *g_pActivePlayer;
extern GVState *pGV;
extern char G_MainLocDbase[];
extern char G_HelpLocDbase[];
extern char g_LocDBaseData[];
extern char g_HelpLocDbaseData[];
extern char D_L01_00291C18[];
extern char D_L01_00291C30[];
extern unsigned int HUD_gFontColorEntry[];

extern void HUD_LoadHud__Fv(void);
extern void HUD_Init__FP4VEC4(void *v);
extern void LOCDBASE_Init__FP14tLOCDBASE_DATAPUcPcUi(void *db, unsigned char *a, char *b, unsigned int c);
extern int LOCDBASE_LoadLocalizationDatabase__FP14tLOCDBASE_DATAUcb(void *db, unsigned char lang, int flag);
extern void LOCDBASE_CopyColorTable__FP14tLOCDBASE_DATAPUi(void *db, unsigned int *colors);
extern void func_L01_01E658(void);
extern int GLOBAL_GetFlag__FUiUc(unsigned int flag, unsigned char mask);
extern void UPDATE_CountdownToWeaponLevelup__FUi(unsigned int v);
extern void PLAYER_PostInit__Fv(void);
extern void *GADGET_GetData__FUi(unsigned int id);
extern void PAR_PostInit__Fv(void);
extern void DRAW_PostInit__Fv(void);
extern void ACTOR_PostInit__Fv(void);
extern void LWMODEL_PostInit__Fv(void);
extern void MEMCARDCLIENT_SetMemcardFileType__F17eMEMCARD_FILETYPEb(int type, int flag);
extern void MEMCARDCLIENT_LoadWallPaper__Fb(int flag);

void LEVEL_PostLoadLevelInit__Fv(void)
{
    unsigned int lang = 0;
    unsigned int colors[16];
    int countdown;

    HUD_LoadHud__Fv();
    HUD_Init__FP4VEC4((char *)g_pActivePlayer + 0x30);
    if (pGV != 0) {
        lang = pGV->lang_3C;
    }
    LOCDBASE_Init__FP14tLOCDBASE_DATAPUcPcUi(G_MainLocDbase, (unsigned char *)g_LocDBaseData,
                                             D_L01_00291C18, 0x32C00);
    lang &= 0xFF;
    if (LOCDBASE_LoadLocalizationDatabase__FP14tLOCDBASE_DATAUcb(G_MainLocDbase, lang, 1)) {
        LOCDBASE_CopyColorTable__FP14tLOCDBASE_DATAPUi(G_MainLocDbase, HUD_gFontColorEntry);
    }
    LOCDBASE_Init__FP14tLOCDBASE_DATAPUcPcUi(G_HelpLocDbase, (unsigned char *)g_HelpLocDbaseData,
                                             D_L01_00291C30, 0x10000);
    if (LOCDBASE_LoadLocalizationDatabase__FP14tLOCDBASE_DATAUcb(G_HelpLocDbase, lang, 0)) {
        LOCDBASE_CopyColorTable__FP14tLOCDBASE_DATAPUi(G_HelpLocDbase, colors);
    }
    func_L01_01E658();
    countdown = GLOBAL_GetFlag__FUiUc(0x48, 0xFF);
    if (countdown) {
        UPDATE_CountdownToWeaponLevelup__FUi(countdown);
    }
    PLAYER_PostInit__Fv();
    if (g_pActivePlayer != 0) {
        ((GadgetState *)GADGET_GetData__FUi(0x14))->f60 = 0;
    }
    PAR_PostInit__Fv();
    DRAW_PostInit__Fv();
    ACTOR_PostInit__Fv();
    LWMODEL_PostInit__Fv();
    MEMCARDCLIENT_SetMemcardFileType__F17eMEMCARD_FILETYPEb(0, 1);
    MEMCARDCLIENT_LoadWallPaper__Fb(1);
}
