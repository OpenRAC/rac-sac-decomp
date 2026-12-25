/* SCRNGALACTICMAP_Update__Fv -- 1024 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the galactic map screen: waits for the planet picture and text, moves
 * between planets, and on confirmation sets the mission flags and leaves for
 * the chosen level. An unknown load state writes to address zero,
 * as the retail code does.
 * The challenge number 13 is not certain: 14 and 15 read the same flag.
 * The results of the text requests, the sounds, the entry and exit animations, the
 * movie request, the level change, the challenge list update and the first menu's
 * update are not used.
 */

struct tMISSION {
    char pad_00[0x30];
    int level __attribute__((aligned(8)));  /* 0x30 */
    int part;                               /* 0x34 */
    char pad_38[0x8];
    unsigned int textId;                    /* 0x40 */
    unsigned int planet;                    /* 0x44 */
};

struct tPAUSEMENU_NODE {
    char pad_00[0xD0];
    union {
        struct tMISSION *mission;
        int id;
    } data;                     /* 0xD0 */
};

typedef struct tPAUSEMENU tPAUSEMENU;
typedef struct tHUDCYCLEFX tHUDCYCLEFX;
typedef struct HUD_BoundingBox16 {
    int left, top, right, bottom;
} HUD_BoundingBox16;

/* The load state of the screen. */
extern struct {
    int value;
} D_L01_00262388;

/* The mission whose picture and text are shown. */
extern struct {
    struct tMISSION *mission;
} D_L01_0025EF18;

/* Frames left before the new picture is shown. */
extern struct {
    int frames;
} D_L01_0025EF14;

extern int D_L01_0025EF08;
extern int D_L01_0025EF0C;
extern unsigned char D_L01_00262321;
extern tPAUSEMENU D_L01_003A63F8;
extern tPAUSEMENU D_L01_003A6350;
extern HUD_BoundingBox16 D_L01_003A6548;
extern int g_NextLevel;
extern int G_levelId;
extern tHUDCYCLEFX PAUSEMODE_G_CursorCycleFx;

extern int BACKG_TEXTSTREAMER_RequestLoad__FUiUi(unsigned int a, unsigned int b);
extern int BACKG_TEXTSTREAMER_GetSlotStatus__FUi(unsigned int slot);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern int CanReturnToGame__Fv(void);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void func_L01_09B6A0(void);
extern struct tPAUSEMENU_NODE *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern int IsSameLevel__FP8tMISSIONP15tPAUSEMENU_NODE(struct tMISSION *mission, struct tPAUSEMENU_NODE *node);
extern int PAUSEMODE_RequestPreviousPauseScreen__Fv(void);
extern int StartLevelEntryAnimation__Fv(void);
extern int StartLevelExitAnimation__Fv(void);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int id, unsigned char value, unsigned char mask);
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);
extern void SetNextLevel__Fi(int level);
extern void SCRNGALACTICMAP_Level5MovieHackFinishedCallback__FPv(void *arg);
extern struct AglMovie *VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, int loop, void (*done)(void *), void *data, int priority, int skippable);
extern int UPDATE_ChangeToLevel__Fib(int level, int now);
extern int PAUSEMENU_Update__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int buttons);
extern int UpdateChallengeList__Fv(void);
extern void HUDFXCYCLE_Update__FP11tHUDCYCLEFX(tHUDCYCLEFX *fx);
extern void GetPlanetBB__FR17HUD_BoundingBox16Ui(HUD_BoundingBox16 *box, unsigned int planet);
extern void InitDialogText__FUi(unsigned int id);

/* True while the picture of the planet is still being read. */
static __inline__ int IsLoading(void)
{
    return D_L01_00262388.value == 1;
}

static __inline__ int SectionOfChallenge(int challenge)
{
    return challenge != 0 ? (challenge - 1) / 3 + 1 : 0;
}

/* Tells whether a vehicle challenge was won. */
static __inline__ unsigned int IsChallengeWon(int challenge, unsigned char bit)
{
    return GLOBAL_GetFlagBitU16__FUiUc((SectionOfChallenge(challenge) - 1) * 2, bit);
}

/* Goes back to the previous pause screen, or to the game without one. */
static __inline__ void LeaveScreen(void)
{
    if (!PAUSEMODE_RequestPreviousPauseScreen__Fv()) {
        StartLevelEntryAnimation__Fv();
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
    }
}

void SCRNGALACTICMAP_Update__Fv(void)
{
    unsigned int pressed;

    switch (D_L01_00262388.value) {
    case 0:
        BACKG_TEXTSTREAMER_RequestLoad__FUiUi(0, 1);
        D_L01_00262388.value = 1;
        break;
    case 1:
        if (BACKG_TEXTSTREAMER_GetSlotStatus__FUi(0) == 5) {
            D_L01_00262388.value = 4;
        }
        break;
    case 2:
        if (D_L01_0025EF14.frames != 0) {
            D_L01_0025EF14.frames--;
        } else {
            D_L01_0025EF14.frames = 10;
            D_L01_00262388.value = 3;
        }
        break;
    case 3:
    case 4:
        break;
    default:
        *(int *)0 = 0;
        break;
    }

    if (IsLoading()) {
        return;
    }

    pressed = CONTROLLER_GetButtonsPressedWithAnalog__FUi(1);
    if (CanReturnToGame__Fv() && (pressed & 0x400) && !D_L01_00262321) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
    } else if (pressed & 0x10) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        HUDSOUND_Play__F9eHUDSOUND(7);
        if (D_L01_0025EF08 == 1) {
            D_L01_0025EF08 = 0;
            D_L01_00262388.value = 4;
        } else if (!D_L01_00262321) {
            LeaveScreen();
        }
    } else if (pressed & 0x80) {
        HUDSOUND_Play__F9eHUDSOUND(1);
        if (D_L01_0025EF08 == 0) {
            D_L01_0025EF08 = 1;
            func_L01_09B6A0();
        } else if (D_L01_0025EF08 == 1) {
            struct tMISSION *mission = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_003A63F8)->data.mission;
            struct tPAUSEMENU_NODE *node = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_003A6350);

            if (IsSameLevel__FP8tMISSIONP15tPAUSEMENU_NODE(mission, node) && !D_L01_00262321) {
                HUDSOUND_Play__F9eHUDSOUND(7);
                LeaveScreen();
            } else {
                if (mission->level == 4) {
                    if (node->data.id == 0x15E2) {
                        GLOBAL_SetFlag__FUiUcUc(0xA9, 1, 0xFF);
                    }
                    if (node->data.id == 0x15E4) {
                        GLOBAL_SetFlag__FUiUcUc(0xA9, 0, 0xFF);
                    }
                }
                if (mission->level == 11 && mission->part == 8) {
                    GLOBAL_SetFlag__FUiUcUc(0xC8, 1, 0xFF);
                } else {
                    GLOBAL_SetFlag__FUiUcUc(0xC8, 0, 0xFF);
                }
                GLOBAL_SetFlag__FUiUcUc(0xCA, 1, 0xFF);
                SetNextLevel__Fi(mission->level);
                if (G_levelId == 14 && g_NextLevel == 15 && !IsChallengeWon(13, 2)) {
                    UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
                    VID_MovieRequest__FUibPFPv_vPviT1(2, 1, SCRNGALACTICMAP_Level5MovieHackFinishedCallback__FPv, 0, 0, 1);
                    return;
                }
                StartLevelExitAnimation__Fv();
                UPDATE_ChangeToLevel__Fib(g_NextLevel, 1);
            }
        }
    } else if (D_L01_0025EF08 == 0) {
        if (D_L01_0025EF0C != 0) {
            D_L01_0025EF18.mission = 0;
            PAUSEMENU_Update__FP10tPAUSEMENUUi(&D_L01_003A6350, pressed);
        }
    } else {
        struct tMISSION *mission;

        if (PAUSEMENU_Update__FP10tPAUSEMENUUi(&D_L01_003A63F8, pressed)) {
            UpdateChallengeList__Fv();
        }
        mission = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_003A63F8)->data.mission;
        if (D_L01_0025EF18.mission != mission) {
            HUDFXCYCLE_Update__FP11tHUDCYCLEFX(&PAUSEMODE_G_CursorCycleFx);
            BACKG_TEXTSTREAMER_RequestLoad__FUiUi(1, mission->planet);
            GetPlanetBB__FR17HUD_BoundingBox16Ui(&D_L01_003A6548, mission->planet);
            D_L01_0025EF14.frames = 10;
            D_L01_00262388.value = 2;
            D_L01_0025EF18.mission = mission;
            InitDialogText__FUi(mission->textId);
        }
    }
    HUDFXCYCLE_Update__FP11tHUDCYCLEFX(&PAUSEMODE_G_CursorCycleFx);
}
