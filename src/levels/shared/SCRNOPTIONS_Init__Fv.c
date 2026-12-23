/* SCRNOPTIONS_Init__Fv -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens the options screen: decides whether it lists saves at once, locks the
 * power button for that, and enables the load and save entries when allowed.
 */

typedef struct tPAUSEMENUITEM {
    char pad_00[0xCC];
    unsigned char enabled;          /* 0xCC */
} tPAUSEMENUITEM;

extern unsigned char G_listSaveFromGame;
extern unsigned char G_listSaveFromHardcorePrompt;
extern unsigned char G_SCRNOPTIONS_visited;
extern unsigned char D_L01_002630FC;
extern int D_L01_00263100;
extern int D_L01_00263104;
extern unsigned char D_L01_0026310C;
extern unsigned char D_L01_00263138;
extern unsigned char D_L01_0026313C;
extern tPAUSEMENUITEM D_L01_00263140;
extern tPAUSEMENUITEM D_L01_00263228;
extern int D_L01_0026368C;

extern void MCPI_PowerLock__Fv(void);
extern int MEMCARDCLIENT_GetCurrentRequestId__Fv(void);
extern void SCRNOPTIONS_SetMenuDataHackery__Fv(void);

static __inline__ unsigned char IsListingSaves(void)
{
    if (G_listSaveFromGame || G_listSaveFromHardcorePrompt)
        return 1;
    return 0;
}

void SCRNOPTIONS_Init__Fv(void)
{
    D_L01_002630FC = 0;
    D_L01_0026313C = 0;
    D_L01_00263100 = IsListingSaves();
    D_L01_00263104 = 0;
    if (D_L01_00263100 == 1 && !D_L01_0026313C) {
        MCPI_PowerLock__Fv();
        D_L01_0026313C = 1;
    }
    D_L01_0026368C = MEMCARDCLIENT_GetCurrentRequestId__Fv();
    G_SCRNOPTIONS_visited = 1;
    SCRNOPTIONS_SetMenuDataHackery__Fv();
    D_L01_00263140.enabled = 1;
    D_L01_00263228.enabled = 1;
    if (D_L01_0026310C) {
        D_L01_00263140.enabled = 0;
        D_L01_00263228.enabled = 0;
    }
    D_L01_00263138 = 0;
}
