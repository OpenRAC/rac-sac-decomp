/* GCS_HudUpdate__Fv -- 236 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Hides the counters in level 32 and lets a button press complete it;
 * otherwise refreshes the HUD of the mode and runs out the help timer.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0F73D0.c.
 */

typedef struct {
    char pad_00000[0x44048];
    float helpTimer; /* 0x44048 */
} GCS;

extern int G_levelId;
extern GCS g_gcs;
extern unsigned char G_SCRNOPTIONS_visited;

extern void HUD_HideAmmoCounter__FUi(unsigned int player);
extern void HUD_HideBoltCounter__FUi(unsigned int player);
extern void HUD_HideHealth__FUi(unsigned int player);
extern void PAUSEMODE_RefreshNoPauseMode__FUi(unsigned int mode);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern void GCS_CompleteLevel__Fv(void);
extern void HUD_SetMainHudMode__F16eHUD_MAINHUDMODEUi(int mode, unsigned int player);
extern void SCRNQUICKSEL_RefreshNoQuickSelect__FUi(unsigned int mode);
extern void PAUSEMODE_RefreshSetPauseModeEntryScreen__FUi(unsigned int screen);
extern void HUD_ShowAmmoCounter__Fi(int time);
extern void HUDHELP_Hide__Fv(void);

/* Runs out the help timer, at once when the options screen was visited. */
static __inline__ void UpdateHelpTimer(GCS *gcs)
{
    if (gcs->helpTimer > 0.0f) {
        gcs->helpTimer -= 1.0f;
        if (gcs->helpTimer <= 0.0f || G_SCRNOPTIONS_visited != 0) {
            gcs->helpTimer = 0.0f;
            HUDHELP_Hide__Fv();
        }
    }
}

void GCS_HudUpdate__Fv(void)
{
    if (G_levelId == 32) {
        HUD_HideAmmoCounter__FUi(3);
        HUD_HideBoltCounter__FUi(3);
        HUD_HideHealth__FUi(3);
        PAUSEMODE_RefreshNoPauseMode__FUi(4);
        if (CONTROLLER_GetButtonsPressed__FUi(1) & 0x400) {
            GCS_CompleteLevel__Fv();
            return;
        }
    }
    HUD_SetMainHudMode__F16eHUD_MAINHUDMODEUi(1, 3);
    SCRNQUICKSEL_RefreshNoQuickSelect__FUi(20);
    PAUSEMODE_RefreshSetPauseModeEntryScreen__FUi(22);
    HUD_ShowAmmoCounter__Fi(75);
    UpdateHelpTimer(&g_gcs);
}
