/* SCRNSPECIALMENU_Update__Fv -- 360 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Handles the special-features menu: back and start buttons, confirming the
 * selected entry (changing screen, or jumping to the bonus level) and moving the
 * cursor, then refreshes the cursor colour.
 */

typedef struct MenuNode {
    int id;                                 /* 0x00 */
    char pad_04[0xC8];
    unsigned char enabled;                  /* 0xCC */
    char pad_CD[3];
    int screen;                             /* 0xD0 */
} MenuNode;

typedef struct tPAUSEMENU {
    MenuNode **nodes;                       /* 0x00 */
    int f04;                                /* 0x04 */
    int current;                            /* 0x08 */
    char pad_0C[0x10];
    unsigned int cursorColor;               /* 0x1C */
} tPAUSEMENU;

typedef struct tHUDCYCLEFX tHUDCYCLEFX;
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int mask);
extern void HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void PAUSEMODE_RequestScreen__FUi(unsigned int screen);
extern MenuNode *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern void PAUSEMENU_Update__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int buttons);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int flags);
extern void SetNextLevel__Fi(int level);
extern void UPDATE_ChangeToLevel__Fib(int level, int now);
extern unsigned int HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(tHUDCYCLEFX *fx);
extern tHUDCYCLEFX PAUSEMODE_G_CursorCycleFx;
extern int g_NextLevel;
extern tPAUSEMENU D_L01_00263D40;
extern int D_L01_00263DE4;

void SCRNSPECIALMENU_Update__Fv(void)
{
    unsigned int buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);

    if (buttons & 0x400) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        HUDSOUND_Play__F9eHUDSOUND(7);
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
    } else if (buttons & 0x10) {
        HUDSOUND_Play__F9eHUDSOUND(7);
        PAUSEMODE_RequestScreen__FUi(D_L01_00263DE4 != 0 ? D_L01_00263DE4 : 3);
        D_L01_00263DE4 = 0;
    } else if (buttons & 0x80) {
        if (D_L01_00263D40.nodes[D_L01_00263D40.current]->enabled) {
            MenuNode *node;
            int screen;

            HUDSOUND_Play__F9eHUDSOUND(1);
            node = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_00263D40);
            screen = D_L01_00263D40.nodes[D_L01_00263D40.current]->screen;
            if (screen == 0) {
                HUDSOUND_Play__F9eHUDSOUND(7);
                UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
            } else if (node->id == 0xA68) {
                SetNextLevel__Fi(node->screen);
                UPDATE_ChangeToLevel__Fib(g_NextLevel, 1);
            } else {
                HUDSOUND_Play__F9eHUDSOUND(6);
                PAUSEMODE_RequestScreen__FUi(screen);
            }
        }
    } else {
        PAUSEMENU_Update__FP10tPAUSEMENUUi(&D_L01_00263D40, buttons);
    }
    D_L01_00263D40.cursorColor = HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(&PAUSEMODE_G_CursorCycleFx);
}
