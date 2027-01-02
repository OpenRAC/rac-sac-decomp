/* SCRNVEHICLECHALLENGES_Update__Fv -- 664 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the vehicle challenge screen. A finished or failed challenge is announced until
 * the player confirms it; otherwise the menu runs, and choosing an item starts its
 * challenge or leaves for the highest level, after the movie of the section when it was
 * not seen yet.
 */

typedef struct tPAUSEMENU tPAUSEMENU;

typedef struct {
    char pad_00[0xD0];
    unsigned int challenge;         /* 0xD0 */
    int isExit;                     /* 0xD4 */
    int isAvailable;                /* 0xD8 */
    int unk_DC;                     /* 0xDC */
} ChallengeMenuItem;

typedef struct {
    int unk_00;                     /* 0x00 */
    int firstName;                  /* 0x04 */
} ChallengeLevelInfo;

typedef struct {
    int name;                       /* 0x00 */
    int unk_04;                     /* 0x04 */
    unsigned char isAvailable;      /* 0x08 */
    unsigned int bolts;             /* 0x0C */
} ChallengeSelection;

extern int G_levelId;
extern char D_L01_003AA480[0x80];
extern tPAUSEMENU D_L01_003AA380;
extern ChallengeLevelInfo *D_L01_00268368;
extern ChallengeSelection D_L01_003AA370;

extern int VehicleChallengeController_WasCompletionAcknowledged__Fv(void);
extern int VehicleChallengeController_WasFailureAcknowledged__Fv(void);
extern void VehicleChallengeController_NotifyCompletionAcknowledge__Fv(void);
extern void VehicleChallengeController_NotifyFailureAcknowledge__Fv(void);
extern unsigned int VehicleChallengeController_GetCurrentChallenge__Fv(void);
extern void VehicleChallengeController_StartChallenge__FUiUi(unsigned int challenge, unsigned int level);
extern unsigned int VehicleChallengeGlobal_GetPrevRewardBolts__FUiUi(unsigned int challenge, unsigned int level);
extern unsigned int VehicleChallengeGlobal_GetRewardBolts__FUiUi(unsigned int challenge, unsigned int level);
extern char *GetStr__Fi(int id);
extern int snprintf(char *buf, unsigned int size, const char *fmt, ...);
extern void HUDDIAG_Show__FUiPcN21(unsigned int kind, char *text, char *button0, char *button1);
extern int HUDDIAG_GetLastInput__Fv(void);
extern ChallengeMenuItem *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern unsigned long long PAUSEMENU_Update__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int buttons);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int mask);
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);
extern unsigned int func_L01_0AF568(void);
extern void D_L01_000AF5C0(void *user);
struct AglMovie;
extern struct AglMovie *VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, int loop, void (*callback)(void *), void *user, int unk, int skippable);
extern int GLOBALVARS_GetHighestLevelCanGoTo__Fv(void);
extern int UPDATE_ChangeToLevel__Fib(int level, int save);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern int PAUSEMODE_RequestScreen__FUi(unsigned int screen);

static __inline__ int SectionOfLevel(int level)
{
    return level != 0 ? (level - 1) / 3 + 1 : 0;
}

static __inline__ unsigned int IsMovieSeen(int level, unsigned int movie)
{
    return GLOBAL_GetFlagBitU16__FUiUc((SectionOfLevel(level) - 1) * 2, movie);
}

static __inline__ int HasMovie(unsigned int movie)
{
    return movie != 0xF;
}

/* Boolean parameter: the condition is evaluated to a byte before it is tested. */
static __inline__ int IsTrue(unsigned char value)
{
    return value;
}

void SCRNVEHICLECHALLENGES_Update__Fv(void)
{
    if (!VehicleChallengeController_WasCompletionAcknowledged__Fv()) {
        unsigned int bolts = VehicleChallengeGlobal_GetPrevRewardBolts__FUiUi(VehicleChallengeController_GetCurrentChallenge__Fv(), G_levelId);

        snprintf(D_L01_003AA480, sizeof(D_L01_003AA480), GetStr__Fi(0x1220), bolts);
        HUDDIAG_Show__FUiPcN21(1, D_L01_003AA480, GetStr__Fi(0x71F), 0);
        if (HUDDIAG_GetLastInput__Fv() == 1) {
            VehicleChallengeController_NotifyCompletionAcknowledge__Fv();
        }
    } else if (!VehicleChallengeController_WasFailureAcknowledged__Fv()) {
        char *text = GetStr__Fi(0x1221);

        HUDDIAG_Show__FUiPcN21(1, text, GetStr__Fi(0x71F), 0);
        if (HUDDIAG_GetLastInput__Fv() == 1) {
            VehicleChallengeController_NotifyFailureAcknowledge__Fv();
        }
    } else {
        ChallengeMenuItem *item = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_003AA380);
        unsigned int buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);

        if (item != 0) {
            D_L01_003AA370.name = D_L01_00268368->firstName + item->challenge;
            D_L01_003AA370.unk_04 = item->unk_DC;
            D_L01_003AA370.isAvailable = item->isAvailable != 0;
            D_L01_003AA370.bolts = VehicleChallengeGlobal_GetRewardBolts__FUiUi(item->challenge, G_levelId);
            if (buttons & 0x80) {
                if (item->isExit != 0) {
                    unsigned int movie;

                    if (IsTrue(HasMovie(movie = func_L01_0AF568()) && !IsMovieSeen(G_levelId, movie))) {
                        VID_MovieRequest__FUibPFPv_vPviT1(movie, 0, D_L01_000AF5C0, 0, 0, 1);
                    } else {
                        UPDATE_ChangeToLevel__Fib(GLOBALVARS_GetHighestLevelCanGoTo__Fv(), 1);
                    }
                } else if (item->isAvailable != 0) {
                    HUDSOUND_Play__F9eHUDSOUND(1);
                    UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
                    VehicleChallengeController_StartChallenge__FUiUi(item->challenge, G_levelId);
                }
            } else if (buttons & 0x10) {
                PAUSEMODE_RequestScreen__FUi(0xE);
            } else {
                PAUSEMENU_Update__FP10tPAUSEMENUUi(&D_L01_003AA380, buttons);
            }
        }
    }
}
