/* Arena_DefaultUpdateState__FP4MobyT0 -- 2060 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the shared part of an arena's state: waits for or starts a challenge, shows
 * the round counter, reports success with the reward or failure, records what was
 * won and unlocked, and leaves through a restart or a change of level.
 * The reward state refreshes the map item and the pause menu entry a second time.
 * Both ways out of the waiting state set mode 2. The results of the calls that set the
 * pause mode, the gadget ownership, the next level and the movie are not used.
 */

#define ARENA_LAST_CHALLENGE 5
#define ARENA_NO_MOVIE 15

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    } while (0)

typedef struct ArenaReward {
    int type;                   /* 0x00 */
    unsigned int bolts;         /* 0x04 */
    unsigned int item;          /* 0x08 */
    unsigned int mod;           /* 0x0C */
} ArenaReward;

typedef struct ArenaFlags {
    char pad_00[0x14];
    unsigned int flag;          /* 0x14 */
    unsigned char firstWonBit;  /* 0x18 */
    char pad_19[0x3];
    unsigned char allWonBit;    /* 0x1C */
} ArenaFlags;

typedef struct ArenaChallenge {
    char pad_00[0x20];
    ArenaFlags *flags;          /* 0x20 */
    char pad_24[0x4];
    int index;                  /* 0x28 */
    int lastIndex;              /* 0x2C */
    char pad_30[0x4];
    float timer;                /* 0x34 */
    unsigned char inChallenge;  /* 0x38 */
    unsigned char quit;         /* 0x39 */
} ArenaChallenge;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
} Moby;

typedef struct ItemDef {
    char pad_00[0x10];
    int nameId;                 /* 0x10 */
} ItemDef;

typedef struct GlobalVars {
    char pad_000[0xED8];
    int unk_ED8;                /* 0xED8 */
} GlobalVars;

typedef struct PLAYER PLAYER;

extern ArenaChallenge D_L01_002541B8;
extern int D_L01_00254A20;
extern int D_L01_00254A24;
extern char D_L01_00254A28[0x100];
extern unsigned char D_L01_00254B28;
extern unsigned char D_L01_00254B29;
extern int D_L01_0031C580;
extern int G_levelId;
extern int g_NextLevel;
extern PLAYER *g_pActivePlayer;
extern GlobalVars *pGV;

extern void SCRNCHALLMENU_SetMapItemAvail__Fv(void);
extern void PAUSEMODE_RefreshSetPauseModeEntryScreen__FUi(unsigned int screen);
extern unsigned int PAUSEMODE_SetPauseMode__FUibT1(unsigned int mode, int a1, int a2);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern void GADGET_ResetAllRatchetWeaponAmmoToRespectiveMax__Fv(void);
extern int GADGET_PlayerHasButItIsHidden__FUi(unsigned int gadget);
extern unsigned int GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(unsigned int gadget, int status, int a2);
extern ItemDef *GADGET_GetModDef__FUi(unsigned int mod);
extern unsigned int GADGET_GetCurrentPowerLevel__FUi(unsigned int gadget);
extern void WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi(PLAYER *player, char *out, unsigned int gadget, unsigned int level, int full, unsigned int size);
extern void BREAKABLE_TurnOffBoltSpew__Fv(void);
extern void BREAKABLE_TurnOnBoltSpew__Fv(void);
extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int index, unsigned char value, unsigned char mask);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int flag, unsigned char value, unsigned char bit);
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);
extern void GLOBAL_SetFlagBitU16__FUiUsUc(unsigned int flag, unsigned short value, unsigned char bit);
extern void GLOBALVARS_SetCanGoToLevel__FUib(unsigned int level, int can);
extern void GLOBALVARS_ResetBoltMultiplier__Fv(void);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void HUDROUNDCOUNTER_Refresh__FUiUiUiUcPCc(unsigned int textId, unsigned int round, unsigned int total, unsigned char alpha, const char *text);
extern void LEVEL_OnSuccessfulCompletion__Fv(void);
extern void LEVEL_RequestRestart__Fv(void);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int duration, int a3, int a4);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern void HUDHELP_ForgetCurrentHelpWasShown__Fv(void);
extern char *GetStr__Fi(int id);
extern int sprintf(char *out, const char *format, ...);
extern void SCRNPAUSEDPROMPT_ShowPrompt__FPcT0(char *text, char *prompt);
extern void SCRNPAUSEDPROMPT_SetExitCB__FPFPv_vPv(void (*callback)(void *data), void *data);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha, unsigned char layer, unsigned char frames, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern void SetNextLevel__Fi(int level);
extern int UPDATE_ChangeToLevel__Fib(int level, int flag);
extern void MEMCARDCLIENT_RequestAutoSave__Fib(int level, int a1);
struct AglMovie;
extern struct AglMovie *VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, int a1, void (*callback)(void *data), void *data, int a4, int a5);
extern unsigned int func_L01_048268(unsigned int level, unsigned int challenge);
extern void func_L01_040330(unsigned int level, unsigned int challenge);
extern void func_L01_0402C8(unsigned int level, unsigned int challenge);
extern void func_L01_040FE0(Moby *self);
extern void D_L01_0003F628(void *data);
extern void func_L01_040F40(void *data);
extern void Arena_FinishFailCB__FPv(void *data);
extern ArenaReward *Arena_GetReward__FUi(unsigned int challenge);
extern void Arena_ScaleReward__FP11ArenaRewardT0Ui(ArenaReward *out, ArenaReward *reward, unsigned int timesWon);
extern int Arena_GetEnterMovie__Fv(void);
extern int Arena_GetTotalChallengeCount__Fi(int level);
extern unsigned int Arena_GetWinCount__FUiUi(unsigned int level, unsigned int challenge);
extern void Arena_StartChallenge__FUii(unsigned int challenge, int level);

static __inline__ int GetPlanet(int level)
{
    if (level != 0)
        return (level - 1) / 3 + 1;
    return 0;
}

static __inline__ void GetGadgetName(PLAYER *player, char *out, unsigned int gadget, unsigned int size)
{
    WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi(player, out, gadget, GADGET_GetCurrentPowerLevel__FUi(gadget), 0, size);
}

void Arena_DefaultUpdateState__FP4MobyT0(Moby *self, Moby *controller)
{
    SCRNCHALLMENU_SetMapItemAvail__Fv();
    PAUSEMODE_RefreshSetPauseModeEntryScreen__FUi(15);
    if (D_L01_002541B8.quit) {
        self->mode = 7;
        D_L01_002541B8.quit = 0;
    }

    switch (self->mode) {
    case 1: {
        unsigned int requested;

        if (!GADGET_PlayerHasGadget__FUi(0x1B)) {
            BREAKABLE_TurnOffBoltSpew__Fv();
        } else {
            BREAKABLE_TurnOnBoltSpew__Fv();
        }
        requested = GLOBAL_GetFlag__FUiUc(0xAC, 0xFF);
        if (requested) {
            GLOBAL_SetFlag__FUiUcUc(0xAC, 0, 0xFF);
            D_L01_002541B8.index = requested - 1;
            self->mode = 2;
        } else {
            PAUSEMODE_SetPauseMode__FUibT1(0x23, 0, 0);
            self->mode = 2;
        }
        D_L01_002541B8.quit = 0;
        D_L01_002541B8.inChallenge = 0;
        D_L01_002541B8.timer = 0.0f;
        break;
    }
    case 2:
        if (D_L01_002541B8.index >= 0) {
            int i;

            self->phase = D_L01_002541B8.index;
            self->mode = 3;
            D_L01_0031C580 = 0;
            GADGET_ResetAllRatchetWeaponAmmoToRespectiveMax__Fv();
            CONTROLLER_SetActiveContext__FUi(2);
            D_L01_00254B28 = 1;
            for (i = 0; i < 9; i++) {
                if (GADGET_PlayerHasButItIsHidden__FUi(i + 2)) {
                    GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(i + 2, 1, 1);
                }
            }
        }
        break;
    case 4:
    case 5:
        HUDROUNDCOUNTER_Refresh__FUiUiUiUcPCc(0x436, D_L01_00254A24, D_L01_00254A20, 100, 0);
        break;
    case 6:
        LEVEL_OnSuccessfulCompletion__Fv();
        self->mode = 10;
        D_L01_002541B8.timer = 0.0f;
        D_L01_00254B29 = 0;
        SHOW_HELP("ht_ratchet_woohoo", -250);
        break;
    case 7:
        self->mode = 11;
        break;
    case 8:
        SCRNPAUSEDPROMPT_ShowPrompt__FPcT0(GetStr__Fi(0x3F7), GetStr__Fi(0x71F));
        SCRNPAUSEDPROMPT_SetExitCB__FPFPv_vPv(Arena_FinishFailCB__FPv, self);
        break;
    case 10:
        SCRNCHALLMENU_SetMapItemAvail__Fv();
        PAUSEMODE_RefreshSetPauseModeEntryScreen__FUi(15);
        D_L01_002541B8.timer += 1.0f;
        if (D_L01_002541B8.timer > 45.0f) {
            ArenaReward reward;
            unsigned int timesWon;

            CONTROLLER_SetActiveContext__FUi(0x800);
            timesWon = GLOBAL_GetFlag__FUiUc(func_L01_048268(G_levelId, D_L01_002541B8.index), 0xFF);
            Arena_ScaleReward__FP11ArenaRewardT0Ui(&reward, Arena_GetReward__FUi(D_L01_002541B8.index), timesWon);
            switch (reward.type) {
            case 0:
                sprintf(D_L01_00254A28, GetStr__Fi(0x3F5), reward.bolts);
                break;
            case 1: {
                ItemDef *mod = GADGET_GetModDef__FUi(reward.mod);

                sprintf(D_L01_00254A28, GetStr__Fi(0x3F4), GetStr__Fi(mod->nameId));
                break;
            }
            case 2: {
                char name[0x80];

                GetGadgetName(g_pActivePlayer, name, reward.item, sizeof(name));
                sprintf(D_L01_00254A28, GetStr__Fi(0x3F4), name);
                break;
            }
            case 3:
                sprintf(D_L01_00254A28, GetStr__Fi(0x3F6));
                break;
            case -1:
                sprintf(D_L01_00254A28, GetStr__Fi(0x3F3));
                break;
            }
            if (!D_L01_00254B29) {
                SCRNPAUSEDPROMPT_ShowPrompt__FPcT0(D_L01_00254A28, GetStr__Fi(0x71F));
                SCRNPAUSEDPROMPT_SetExitCB__FPFPv_vPv(D_L01_0003F628, self);
            } else {
                int movie = Arena_GetEnterMovie__Fv();

                if (movie != ARENA_NO_MOVIE) {
                    int flag = (GetPlanet(G_levelId) - 1) * 2;

                    GLOBAL_SetFlagBitU16__FUiUsUc(flag, 1, movie);
                    GLOBAL_SetFlagBitU16__FUiUsUc(flag + 0x7E, 1, movie);
                }
                func_L01_040330(G_levelId, D_L01_002541B8.index);
                func_L01_0402C8(G_levelId, D_L01_002541B8.index);
                if (D_L01_002541B8.index == ARENA_LAST_CHALLENGE) {
                    SetNextLevel__Fi(31);
                    UPDATE_ChangeToLevel__Fib(g_NextLevel, 1);
                    break;
                }
                if (D_L01_002541B8.index == 0) {
                    if (!GLOBAL_GetFlagBit__FUiUc(D_L01_002541B8.flags->flag, D_L01_002541B8.flags->firstWonBit)) {
                        GLOBAL_SetFlagBit__FUiUcUc(D_L01_002541B8.flags->flag, 1, D_L01_002541B8.flags->firstWonBit);
                    }
                    GLOBALVARS_SetCanGoToLevel__FUib(G_levelId + 1, 1);
                }
                if (!GLOBAL_GetFlagBit__FUiUc(D_L01_002541B8.flags->flag, D_L01_002541B8.flags->allWonBit)) {
                    int allWon = 1;
                    int count = Arena_GetTotalChallengeCount__Fi(G_levelId);
                    int i;

                    for (i = 0; i < count; i++) {
                        if (Arena_GetWinCount__FUiUi(G_levelId, i) == 0)
                            allWon = 0;
                    }
                    if (allWon) {
                        GLOBAL_SetFlagBit__FUiUcUc(D_L01_002541B8.flags->flag, 1, D_L01_002541B8.flags->allWonBit);
                    }
                }
                D_L01_002541B8.index = -1;
                D_L01_002541B8.lastIndex = -1;
                GLOBALVARS_ResetBoltMultiplier__Fv();
                if (HUDHELP_IsHelpShowing__Fv()) {
                    HUDHELP_ForgetCurrentHelpWasShown__Fv();
                }
                LEVEL_RequestRestart__Fv();
            }
        }
        break;
    case 11:
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 25, 32, 2, 0);
        if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
            if (D_L01_002541B8.inChallenge) {
                GLOBAL_SetFlag__FUiUcUc(0xAC, D_L01_002541B8.index + 1, 0xFF);
            } else {
                if (D_L01_002541B8.index == ARENA_LAST_CHALLENGE) {
                    SetNextLevel__Fi(31);
                    UPDATE_ChangeToLevel__Fib(g_NextLevel, 1);
                    break;
                }
                D_L01_002541B8.lastIndex = D_L01_002541B8.index;
            }
            D_L01_002541B8.index = -1;
            GLOBALVARS_ResetBoltMultiplier__Fv();
            if (HUDHELP_IsHelpShowing__Fv()) {
                HUDHELP_ForgetCurrentHelpWasShown__Fv();
            }
            MEMCARDCLIENT_RequestAutoSave__Fib(G_levelId, 0);
            LEVEL_RequestRestart__Fv();
        }
        break;
    case 12: {
        int movie;

        if (!GADGET_PlayerHasGadget__FUi(0x1B)) {
            BREAKABLE_TurnOffBoltSpew__Fv();
        } else {
            BREAKABLE_TurnOnBoltSpew__Fv();
        }
        movie = Arena_GetEnterMovie__Fv();
        if (movie != ARENA_NO_MOVIE && !GLOBAL_GetFlagBitU16__FUiUc((GetPlanet(G_levelId) - 1) * 2, movie)) {
            VID_MovieRequest__FUibPFPv_vPviT1(movie, 0, func_L01_040F40, self, 0, 1);
            GLOBAL_SetFlagBitU16__FUiUsUc((GetPlanet(G_levelId) - 1) * 2, 0, movie);
            self->mode = 2;
        } else if (pGV->unk_ED8) {
            func_L01_040FE0(self);
        } else if (movie == ARENA_NO_MOVIE && Arena_GetWinCount__FUiUi(G_levelId, 0) == 0) {
            Arena_StartChallenge__FUii(0, G_levelId);
            self->mode = 2;
        } else {
            self->mode = 1;
            Arena_DefaultUpdateState__FP4MobyT0(self, controller);
        }
        break;
    }
    case 13:
        func_L01_040FE0(self);
        break;
    }
}
