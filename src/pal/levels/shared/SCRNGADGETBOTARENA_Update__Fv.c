/* SCRNGADGETBOTARENA_Update__Fv -- 424 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the gadget bot arena menu: reports the bolts won until the player confirms, then
 * starts the chosen challenge, travels on, leaves the screen or moves in the menu.
 */

typedef struct ArenaMenuNode {
    char pad_00[0xD0];
    int challenge;                  /* 0xD0 */
    int isExit;                     /* 0xD4 */
    int available;                  /* 0xD8 */
    int score;                      /* 0xDC */
} ArenaMenuNode;

typedef struct ArenaInfo {
    int unk_00;
    int firstTitle;                 /* 0x04 */
} ArenaInfo;

typedef struct ArenaSelection {
    int title;                      /* 0x00 */
    int score;                      /* 0x04 */
    unsigned char available;        /* 0x08 */
} ArenaSelection;

typedef struct tPAUSEMENU tPAUSEMENU;

extern tPAUSEMENU D_L01_003A9380;
extern char D_L01_003A9480[0x80];
extern ArenaInfo *D_L01_002637A8;
extern ArenaSelection D_L01_003A9370;
extern int G_levelId;

extern int GadgetBotController_WasCompletionAcknowledged__Fv(void);
extern int GadgetBotController_GetLastBoltReward__Fv(void);
extern void GadgetBotController_NotifyCompletionAcknowledge__Fv(void);
extern void GadgetBotController_ActivateChallenge__FUi(unsigned int challenge);
extern char *GetStr__Fi(int id);
extern int snprintf(char *buf, unsigned int size, const char *fmt, ...);
extern void HUDDIAG_Show__FUiPcN21(unsigned int type, char *text, char *button1, char *button2);
extern int HUDDIAG_GetLastInput__Fv(void);
extern ArenaMenuNode *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int buttons);
extern int GLOBALVARS_GetHighestLevelCanGoTo__Fv(void);
extern void Lvl02Controller_SetActiveSegment__F13TokyoSegments(int segment);
extern unsigned int UPDATE_ChangeToLevel__Fib(int level, int force);
extern void HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern void PAUSEMODE_RequestScreen__FUi(unsigned int screen);
extern void PAUSEMENU_Update__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int buttons);

void SCRNGADGETBOTARENA_Update__Fv(void)
{
    if (!GadgetBotController_WasCompletionAcknowledged__Fv()) {
        int reward = GadgetBotController_GetLastBoltReward__Fv();

        snprintf(D_L01_003A9480, sizeof(D_L01_003A9480), GetStr__Fi(0x11FB), reward);
        HUDDIAG_Show__FUiPcN21(1, D_L01_003A9480, GetStr__Fi(0x71F), 0);
        if (HUDDIAG_GetLastInput__Fv() == 1)
            GadgetBotController_NotifyCompletionAcknowledge__Fv();
    } else {
        ArenaMenuNode *node = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_003A9380);
        unsigned int buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);

        if (node != 0) {
            D_L01_003A9370.title = D_L01_002637A8->firstTitle + node->challenge;
            D_L01_003A9370.score = node->score;
            D_L01_003A9370.available = node->available != 0;
            if (buttons & 0x80) {
                if (node->isExit) {
                    int level = G_levelId;

                    if (level == 4 && GLOBALVARS_GetHighestLevelCanGoTo__Fv() == level)
                        Lvl02Controller_SetActiveSegment__F13TokyoSegments(1);
                    else
                        UPDATE_ChangeToLevel__Fib(GLOBALVARS_GetHighestLevelCanGoTo__Fv(), 1);
                } else if (node->available) {
                    HUDSOUND_Play__F9eHUDSOUND(1);
                    UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
                    GadgetBotController_ActivateChallenge__FUi(node->challenge);
                }
            } else if (buttons & 0x10) {
                PAUSEMODE_RequestScreen__FUi(0xE);
            } else {
                PAUSEMENU_Update__FP10tPAUSEMENUUi(&D_L01_003A9380, buttons);
            }
        }
    }
}
