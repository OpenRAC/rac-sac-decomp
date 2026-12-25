/* SCRNRATCHETARENA_Update__Fv -- 644 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the arena challenge screen: fills in the description and reward of the
 * selected challenge, starts it, plays the exit movie or changes the level when
 * the player confirms, leaves on the back button, and requests the screenshot of
 * the selected challenge. The current item is tested a second time before the
 * screenshot request. The results of the calls that update the menu, play the sound, request the
 * movie, request the pause screen and change the level are dropped.
 */

typedef struct ChallengeNode {
    char pad_00[0xD0];
    unsigned int challenge;     /* 0xD0 */
    int isExit;                 /* 0xD4 */
    int unlocked;               /* 0xD8 */
    int unk_DC;                 /* 0xDC */
} ChallengeNode;

typedef struct tPAUSEMENU { char pad_00[0xA4]; } tPAUSEMENU;

typedef struct AglMovie AglMovie;

typedef struct ArenaScreenInfo {
    int descTextStart;          /* 0x00 */
    int unk_04;                 /* 0x04 */
    int reward;                 /* 0x08 */
    unsigned char unlocked;     /* 0x0C */
    unsigned char canExit;      /* 0x0D */
} ArenaScreenInfo;

extern tPAUSEMENU D_L01_003A9270;
extern ArenaScreenInfo D_L01_003A9260;
extern unsigned char D_L01_00263760;    /* the galactic map is disabled */
extern int G_levelId;
extern int g_NextLevel;

extern ChallengeNode *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern unsigned long long PAUSEMENU_Update__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int buttons);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int pad);
extern int Arena_GetChallengeDescTextIDStart__Fv(void);
extern int Arena_GetReward__FUi(unsigned int challenge);
extern unsigned int Arena_GetWinCount__FUiUi(unsigned int level, unsigned int challenge);
extern void Arena_StartChallenge__FUii(unsigned int challenge, int level);
extern int Arena_GetExitMovie__Fv(void);
extern int Arena_GetLevelToLoad__Fv(void);
extern int Arena_GetScreenshotID__FUi(unsigned int challenge);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);
extern void D_L01_000A2600(void *arg);
extern AglMovie *VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, unsigned char loop,
    void (*done)(void *arg), void *arg, int priority, unsigned char skippable);
extern void SCRNRATCHETARENA_Exit__Fv(void);
extern void SetNextLevel__Fi(int level);
extern int UPDATE_ChangeToLevel__Fib(int level, int record);
extern int PAUSEMODE_RequestScreen__FUi(unsigned int screen);
extern void BACKG_TEXTSTREAMER_RequestLoad__FUiUi(unsigned int slot, unsigned int texture);

/* The planet a level belongs to; every planet has three levels. */
static __inline__ int GetPlanet(int level)
{
    return level != 0 ? (level - 1) / 3 + 1 : 0;
}

static __inline__ void GoToLevel(int level)
{
    SetNextLevel__Fi(level);
    UPDATE_ChangeToLevel__Fib(g_NextLevel, 1);
}

void SCRNRATCHETARENA_Update__Fv(void)
{
    ChallengeNode *node = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_003A9270);
    unsigned int buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);
    int screenshot;

    if (node != 0) {
        D_L01_003A9260.descTextStart = Arena_GetChallengeDescTextIDStart__Fv();
        D_L01_003A9260.unk_04 = node->unk_DC;
        D_L01_003A9260.unlocked = node->unlocked != 0;
        if (node->challenge == 0xFFFFFFFF) {
            D_L01_003A9260.reward = 0;
        } else {
            D_L01_003A9260.reward = Arena_GetReward__FUi(node->challenge);
        }
        if (buttons & 0x80) {
            if (D_L01_00263760) {
                HUDSOUND_Play__F9eHUDSOUND(1);
                if (Arena_GetWinCount__FUiUi(3, 0) != 0) {
                    GoToLevel(0);
                } else {
                    UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
                    Arena_StartChallenge__FUii(0, 3);
                }
            } else if (D_L01_003A9260.canExit && node->isExit != 0) {
                int movie = Arena_GetExitMovie__Fv();

                if (movie != 15 && !GLOBAL_GetFlagBitU16__FUiUc((GetPlanet(G_levelId) - 1) * 2, movie)) {
                    VID_MovieRequest__FUibPFPv_vPviT1(movie, 1, D_L01_000A2600, 0, 0, 1);
                    SCRNRATCHETARENA_Exit__Fv();
                } else {
                    GoToLevel(Arena_GetLevelToLoad__Fv());
                }
            } else if (node->unlocked != 0) {
                HUDSOUND_Play__F9eHUDSOUND(1);
                UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
                Arena_StartChallenge__FUii(node->challenge, G_levelId);
            }
        } else if (buttons & 0x10) {
            if (D_L01_00263760) {
                GoToLevel(0);
            } else {
                SCRNRATCHETARENA_Exit__Fv();
                PAUSEMODE_RequestScreen__FUi(14);
            }
        } else {
            PAUSEMENU_Update__FP10tPAUSEMENUUi(&D_L01_003A9270, buttons);
        }
    }
    if (node != 0 && node->challenge != 0xFFFFFFFF) {
        screenshot = Arena_GetScreenshotID__FUi(node->challenge);
    } else {
        screenshot = 0;
    }
    BACKG_TEXTSTREAMER_RequestLoad__FUiUi(0, screenshot);
}
