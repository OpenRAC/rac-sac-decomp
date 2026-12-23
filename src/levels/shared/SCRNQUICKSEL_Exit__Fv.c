/* SCRNQUICKSEL_Exit__Fv -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the quick select screen: hides its widget, shows the HUD of the game again
 * and gives the controller back to the game.
 */

typedef struct PlayerForm {
    char pad_00[0x44];
    int kind;                       /* 0x44 */
} PlayerForm;

typedef struct PLAYER {
    char pad_000[0x574];
    PlayerForm *form;               /* 0x574 */
} PLAYER;

extern unsigned char D_L01_002636C8;
extern PLAYER *g_pActivePlayer;

extern int HUD_SetWidgetVisibility__FUib(unsigned int widget, int visible);
extern void HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void HUD_ShowAllMainGameHuds__Fv(void);
extern void CHEAT_Reset__Fv(void);
extern int UPDATE_IsAModeChangeInQueue__Fv(void);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void PAUSEMODE_SetStashedControllerContext__FUi(unsigned int context);

void SCRNQUICKSEL_Exit__Fv(void)
{
    if (D_L01_002636C8) {
        switch (g_pActivePlayer->form->kind) {
        case 1:
            HUD_SetWidgetVisibility__FUib(0x26, 0);
            break;
        case 0:
            HUD_SetWidgetVisibility__FUib(0x27, 0);
            break;
        }
        HUDSOUND_Play__F9eHUDSOUND(7);
        HUD_ShowAllMainGameHuds__Fv();
        CHEAT_Reset__Fv();
        if (UPDATE_IsAModeChangeInQueue__Fv()) {
            CONTROLLER_SetActiveContext__FUi(2);
            PAUSEMODE_SetStashedControllerContext__FUi(2);
        }
    }
}
