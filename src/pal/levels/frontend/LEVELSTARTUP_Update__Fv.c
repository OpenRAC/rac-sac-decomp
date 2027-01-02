/* LEVELSTARTUP_Update__Fv -- 4264 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs one frame of the front end start-up: the legal, logo and attract
 * movies, the main menu, and the memory card dialogs that lead to a new or a
 * loaded game. Each state of the update loop is one case of the switch. The European
 * release first lets the player choose the language, in state 4.
 */

typedef struct {
    unsigned char unk_00[0x34]; /* 0x00 */
    int language;               /* 0x34 */
    int unk_38[2];              /* 0x38 */
} GameOptions;

typedef struct {
    char pad_00[0x8];
    GameOptions options;        /* 0x008 */
    char pad_48[0xE84];
    int levelId;                /* 0xECC */
} GlobalVars;

typedef struct tGLOBALVARS_ALL tGLOBALVARS_ALL;

typedef struct {
    char pad_000[0x3C7];
    unsigned char field_3C7;    /* 0x3C7 */
} McpGlobals;

typedef struct {
    char pad_000[0xC];
    unsigned int unk_0C_0 : 2;  /* 0x00C */
    unsigned int hasSave : 1;
    unsigned int unk_0C_3 : 29;
    char pad_010[0x5BC];
    unsigned char idle;         /* 0x5CC */
    unsigned char field_5CD;    /* 0x5CD */
} MemCardManager;

typedef struct {
    char pad_00[0xCC];
    unsigned char enabled;      /* 0xCC */
    int id;                     /* 0xD0 */
} PauseMenuItem;

typedef struct {
    PauseMenuItem **items;      /* 0x00 */
    unsigned int numItems;      /* 0x04 */
    int selection;              /* 0x08 */
    char pad_0C[0x10];
    int cursorColor;            /* 0x1C */
} tPAUSEMENU;

typedef struct {
    char *text;                 /* 0x00 */
} MovieText;

typedef struct MATRIX4 MATRIX4;

typedef enum {
    DIALOG_INPUT_NONE,
    DIALOG_INPUT_ACCEPT,
    DIALOG_INPUT_CANCEL
} DialogInput;

extern int g_UpdateLoopState;
extern int g_PostFade;
extern int g_PostClearBuffer;
extern int g_RenderWhileFading;
extern int g_SleepErrorRetryState;
extern unsigned char s_MovieSkipped;
extern unsigned char s_SkipGameUpdate;
extern unsigned char UPDATE_G_RequestAutoSaveNextLevelChange;
extern GlobalVars *pGV;
extern McpGlobals *g_pMcpGlobals;
extern MemCardManager *_14MemCardManager$s_singletonInstance;
extern tPAUSEMENU g_LevelStartupMainMenu;

extern int D_FE_00105770;           /* state of the previous frame */
extern unsigned char D_FE_0010576C; /* restart the attract countdown */
extern MovieText D_FE_0010532C;     /* text shown over a movie */
extern int D_FE_001053F8;           /* frames left until the attract movie */
extern int D_FE_001053FC;
extern unsigned char D_FE_00105348; /* power switch is locked */
extern PauseMenuItem D_FE_001054E8; /* menu entry that needs a saved game */
extern char D_FE_001BEC70[];        /* dialog text buffer */
extern char D_FE_00105380[];
extern char D_FE_001053A8[];
extern char D_FE_001053D0[];

extern void HUDDIAG_FadeOverlayUpdate__Fv(void);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void CONTROLLER_Update__Fv(void);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern void MemCardMgrUpdate__14MemCardManager(MemCardManager *self);
extern void LogicsStartMemCardFirstCheck__14MemCardManager(MemCardManager *self);
extern void LogicsStartMemCardNewGame__14MemCardManager(MemCardManager *self);
extern void LogicsStartMemCardLoadGame__14MemCardManager(MemCardManager *self);
extern void HUDDIAG_Update__FUi(unsigned int buttons);
extern void HUDDIAG_Show__FUiPcN21(unsigned int type, char *text, char *option1, char *option2);
extern void HUDDIAG_ShowFor__FUi(unsigned int frames);
extern DialogInput HUDDIAG_GetLastInput__Fv(void);
extern void HUDDIAG_Terminate__Fb(int flag);
extern int HUDDIAG_IsShowing__Fv(void);
extern void SOUND_Update__FPC7MATRIX4T0(const MATRIX4 *view, const MATRIX4 *previous);
extern void SOUND_SetGlobalVolume__Ff(float volume);
extern void UPDATE_UpdateNoLcdDimming__Fv(void);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern unsigned int UPDATE_ChangeToLevel__Fib(int level, int force);
extern void FADEOVERLAY_Update__Fv(void);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha, unsigned char layer, unsigned char frames, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern int FADEOVERLAY_IsIdle__Fv(void);
extern char *GetStr__Fi(int id);
extern int sprintf(char *out, const char *format, ...);
extern char *LEVELSTARTUP_GetTrackReelMovieFileName__FUi(unsigned int language);
extern char *LEVELSTARTUP_GetLegalMovieFileName__FUi(unsigned int language);
extern char *LEVELSTARTUP_GetLogosMovieFileName__FUi(unsigned int language);
extern char *LEVELSTARTUP_GetFrontEndAttractFileName__FUi(unsigned int language);
extern void GAMELOCDBASE_UpdateImposeLangSettings__FUi(unsigned int language);
extern void SCRN_CHOOSELANG_Update__Fv(void);
extern void LEVELSTARTUP_ShowDialog__Fv(void);
extern void LEVELSTARTUP_SetState_SetSaveGamePSPContentData__Fv(void);
extern void LEVELSTARTUP_SetState_NEWGAME_WAITING_FOR_FADE_TO_BLACK__Fv(void);
extern void VID_SimplePlayMovie__FPCcPbbi(const char *name, unsigned char *skip, int skippable, int track);
extern void HUDSOUND_Play__F9eHUDSOUND(int sound);
extern unsigned int PAUSEMENU_SeekSelection__FP10tPAUSEMENUUi(tPAUSEMENU *self, unsigned int buttons);
extern void MCPI_PowerLock__Fv(void);
extern void MCPI_PowerUnlock__Fv(void);
extern void GLOBALVARS_Init__FP15tGLOBALVARS_ALLb(tGLOBALVARS_ALL *globals, int keepOptions);
extern void MEMCARDCLIENT_SetAutoSaveSLot__Fi(int slot);
extern void MEMCARDCLIENT_SetSupressMemcardOperation__Fb(int suppress);
extern int MEMCARDCLIENT_MemcardIsBusy__Fb(int wait);
extern int MEMCARDCLIENT_IsMemcardInserted__Fb(int wait);
extern int MEMCARDCLIENT_IsAbortedStatus__Fb(int wait);
extern int MEMCARDCLIENT_ErrorFlag__Fv(void);
extern void MEMCARDCLIENT_ClearError__Fv(void);
extern void MEMCARDCLIENT_ClearAbortedStatus__Fv(void);
extern int MEMCARDCLIENT_GetLastOperationUtilityStatus__Fv(void);
extern int MEMCARDCLIENT_Get_Trc_FileSaveSize__Fv(void);
extern int MEMCARDCLIENT_GetLastEstimatedFileSize__Fv(void);
extern int MEMCARDCLIENT_HaveEnoughFreeRamToCreateSave__Fv(void);
extern void MEMCARDCLIENT_RequestExamineForSacSave__Fv(void);
extern int MEMCARDCLIENT_RequestListLoad__FUi(unsigned int language);
extern int MEMCARDCLIENT_RequestListSave__FiUi(int levelId, unsigned int language);
extern int MEMCARDCLIENT_RequestListDelete__FUi(unsigned int language);
extern int MEMCARDCLIENT_SetMemcardFileType__F17eMEMCARD_FILETYPEb(int type, int flag);
extern void MEMCARDCLIENT_LoadWallPaper__Fb(int flag);
extern void HUDPROMQ_FlushQue__Fv(void);
extern void HUDFXCYCLE_Update__FP11tHUDCYCLEFX(void *fx);
extern int HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(void *fx);

static __inline__ const int *GetLanguageSetting(void)
{
    return &pGV->options.language;
}

void LEVELSTARTUP_Update__Fv(void)
{
    unsigned int buttons;
    unsigned int pressed;
    unsigned int menuButtons;
    unsigned int i;
    int size;
    int track;
    DialogInput input;
    GameOptions options;

    if (D_FE_00105770 != g_UpdateLoopState) {
        D_FE_0010576C = 1;
    }
    D_FE_00105770 = g_UpdateLoopState;

    HUDDIAG_FadeOverlayUpdate__Fv();
    HUD_FontSetColor__FUi(0xFFFFFFFF);
    CONTROLLER_Update__Fv();
    buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(1);
    if (buttons != 0) {
        D_FE_0010576C = 1;
    }
    MemCardMgrUpdate__14MemCardManager(_14MemCardManager$s_singletonInstance);
    HUDDIAG_Update__FUi(buttons);
    SOUND_Update__FPC7MATRIX4T0(0, 0);
    UPDATE_UpdateNoLcdDimming__Fv();
    FADEOVERLAY_Update__Fv();

    switch (g_UpdateLoopState) {
    case 1:
        if (g_pMcpGlobals->field_3C7) {
            g_UpdateLoopState = 3;
        } else {
            g_pMcpGlobals->field_3C7 = 1;
            g_UpdateLoopState = 2;
        }
        break;

    case 2:
        buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(1);
        HUDDIAG_Show__FUiPcN21(1, GetStr__Fi(0xB5A), GetStr__Fi(0x71F), 0);
        HUDDIAG_Update__FUi(buttons);
        if (HUDDIAG_GetLastInput__Fv() == DIALOG_INPUT_ACCEPT) {
            HUDDIAG_Terminate__Fb(0);
            g_UpdateLoopState = 3;
        }
        break;

    case 3:
        g_UpdateLoopState = 4;
        g_PostClearBuffer = 4;
        g_PostFade = 4;
        g_RenderWhileFading = 4;
        GAMELOCDBASE_UpdateImposeLangSettings__FUi(*GetLanguageSetting());
        MEMCARDCLIENT_SetAutoSaveSLot__Fi(-1);
        MEMCARDCLIENT_SetSupressMemcardOperation__Fb(0);
        break;

    case 4:
        SCRN_CHOOSELANG_Update__Fv();
        break;

    case 6:
        g_UpdateLoopState = g_PostClearBuffer;
        break;

    case 5:
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 32, 32, 2, 0);
        if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
            g_UpdateLoopState = g_PostFade;
        }
        break;

    case 7:
        D_FE_0010532C.text = GetStr__Fi(0x78B);
        s_MovieSkipped = 0;
        VID_SimplePlayMovie__FPCcPbbi(LEVELSTARTUP_GetTrackReelMovieFileName__FUi(pGV->options.language), &s_SkipGameUpdate, 1, 0);
        g_UpdateLoopState = 47;
        break;

    case 47:
        if (s_MovieSkipped) {
            g_UpdateLoopState = 12;
        } else {
            g_UpdateLoopState = 5;
            g_PostFade = 9;
            g_RenderWhileFading = 0;
        }
        break;

    case 8:
        D_FE_0010532C.text = 0;
        track = pGV->options.language;
        if (track >= 5) {
            track = 0;
        }
        VID_SimplePlayMovie__FPCcPbbi(LEVELSTARTUP_GetLegalMovieFileName__FUi(pGV->options.language), &s_SkipGameUpdate, 0, track);
        SOUND_SetGlobalVolume__Ff(1.0f);
        g_UpdateLoopState = 6;
        g_PostClearBuffer = 10;
        break;

    case 10:
        D_FE_0010532C.text = 0;
        VID_SimplePlayMovie__FPCcPbbi(LEVELSTARTUP_GetLogosMovieFileName__FUi(pGV->options.language), &s_SkipGameUpdate, 0, 0);
        SOUND_SetGlobalVolume__Ff(1.0f);
        g_UpdateLoopState = 6;
        D_FE_001053FC = 0;
        g_PostClearBuffer = 7;
        break;

    case 9:
        D_FE_0010532C.text = GetStr__Fi(0x78B);
        s_MovieSkipped = 0;
        VID_SimplePlayMovie__FPCcPbbi(LEVELSTARTUP_GetFrontEndAttractFileName__FUi(pGV->options.language), &s_SkipGameUpdate, 1, 0);
        D_FE_001053F8 = 750;
        SOUND_SetGlobalVolume__Ff(1.0f);
        g_UpdateLoopState = 46;
        break;

    case 46:
        if (s_MovieSkipped) {
            g_UpdateLoopState = 12;
        } else {
            g_UpdateLoopState = 5;
            g_PostClearBuffer = 8;
            g_PostFade = 8;
            g_RenderWhileFading = 0;
        }
        break;

    case 12:
        if (D_FE_001053F8 == 0 || --D_FE_001053F8 == 0) {
            g_UpdateLoopState = 6;
            g_PostFade = 6;
            g_RenderWhileFading = 12;
            g_PostClearBuffer = 8;
            break;
        }

        for (i = 0; i < g_LevelStartupMainMenu.numItems; i++) {
            if (g_LevelStartupMainMenu.items[i] == &D_FE_001054E8) {
                if (_14MemCardManager$s_singletonInstance->hasSave) {
                    g_LevelStartupMainMenu.items[i]->enabled = 1;
                } else {
                    g_LevelStartupMainMenu.items[i]->enabled = 0;
                }
            }
        }

        menuButtons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(1);
        if (HUDDIAG_IsShowing__Fv()) {
            HUDDIAG_Update__FUi(menuButtons);
            switch (HUDDIAG_GetLastInput__Fv()) {
            case DIALOG_INPUT_CANCEL:
                HUDDIAG_Terminate__Fb(0);
                break;
            case DIALOG_INPUT_ACCEPT:
                g_UpdateLoopState = 35;
                HUDDIAG_Terminate__Fb(0);
                break;
            case DIALOG_INPUT_NONE:
            default:
                LEVELSTARTUP_ShowDialog__Fv();
                break;
            }
        } else if (menuButtons & 0x80) {
            if (g_LevelStartupMainMenu.items[g_LevelStartupMainMenu.selection]->enabled) {
                if (g_LevelStartupMainMenu.items[g_LevelStartupMainMenu.selection]->id == 0x62) {
                    HUDSOUND_Play__F9eHUDSOUND(1);
                    LEVELSTARTUP_SetState_SetSaveGamePSPContentData__Fv();
                } else if (g_LevelStartupMainMenu.items[g_LevelStartupMainMenu.selection]->id == 0x63) {
                    g_UpdateLoopState = 17;
                    HUDSOUND_Play__F9eHUDSOUND(1);
                } else if (g_LevelStartupMainMenu.items[g_LevelStartupMainMenu.selection]->id == 0x50) {
                    g_UpdateLoopState = 5;
                    g_PostFade = 4;
                    g_RenderWhileFading = 12;
                } else if (g_LevelStartupMainMenu.items[g_LevelStartupMainMenu.selection]->id == 0x4F) {
                    UPDATE_SetGameMode__F14GAME_MODE_LISTUi(18, 0);
                    HUDSOUND_Play__F9eHUDSOUND(1);
                } else {
                    UPDATE_G_RequestAutoSaveNextLevelChange = 0;
                    UPDATE_ChangeToLevel__Fib(g_LevelStartupMainMenu.items[g_LevelStartupMainMenu.selection]->id, 1);
                    HUDSOUND_Play__F9eHUDSOUND(1);
                }
            }
        } else {
            PAUSEMENU_SeekSelection__FP10tPAUSEMENUUi(&g_LevelStartupMainMenu, menuButtons);
        }

        if (D_FE_00105348) {
            MCPI_PowerUnlock__Fv();
            D_FE_00105348 = 0;
        }
        break;

    case 17:
        g_UpdateLoopState = 52;
        break;

    case 18:
        if (!MEMCARDCLIENT_MemcardIsBusy__Fb(1)) {
            MEMCARDCLIENT_RequestListLoad__FUi(pGV->options.language);
            g_UpdateLoopState = 19;
        }
        break;

    case 22:
        pressed = CONTROLLER_GetButtonsPressedWithAnalog__FUi(1);
        size = MEMCARDCLIENT_Get_Trc_FileSaveSize__Fv();
        sprintf(D_FE_001BEC70, GetStr__Fi(0xB01), size);
        HUDDIAG_Show__FUiPcN21(2, D_FE_001BEC70, GetStr__Fi(0x71D), 0);
        HUDDIAG_Update__FUi(pressed);
        if (HUDDIAG_GetLastInput__Fv() == DIALOG_INPUT_CANCEL) {
            HUDDIAG_Terminate__Fb(0);
            g_UpdateLoopState = 12;
        } else if (MEMCARDCLIENT_IsMemcardInserted__Fb(0)) {
            HUDDIAG_Terminate__Fb(0);
            g_UpdateLoopState = 17;
        }
        break;

    case 19:
        if (!MEMCARDCLIENT_MemcardIsBusy__Fb(1)) {
            if (MEMCARDCLIENT_IsAbortedStatus__Fb(1)) {
                g_SleepErrorRetryState = 17;
                g_UpdateLoopState = 42;
                HUDDIAG_Show__FUiPcN21(3, GetStr__Fi(0xB5C), GetStr__Fi(0x71C), GetStr__Fi(0x71D));
            } else if (MEMCARDCLIENT_ErrorFlag__Fv()) {
                g_UpdateLoopState = 12;
            } else {
                MEMCARDCLIENT_GetLastOperationUtilityStatus__Fv();
            }
        }
        break;

    case 21:
        g_UpdateLoopState = 12;
        break;

    case 28:
        g_UpdateLoopState = 50;
        break;

    case 29:
        MEMCARDCLIENT_SetMemcardFileType__F17eMEMCARD_FILETYPEb(0, 1);
        MEMCARDCLIENT_LoadWallPaper__Fb(1);
        LEVELSTARTUP_SetState_NEWGAME_WAITING_FOR_FADE_TO_BLACK__Fv();
        break;

    case 30:
        if (!D_FE_00105348) {
            MCPI_PowerLock__Fv();
            D_FE_00105348 = 1;
        }
        if (!MEMCARDCLIENT_MemcardIsBusy__Fb(1)) {
            if (!MEMCARDCLIENT_IsMemcardInserted__Fb(0)) {
                g_UpdateLoopState = 39;
            } else {
                g_UpdateLoopState = 31;
                MEMCARDCLIENT_RequestExamineForSacSave__Fv();
            }
        }
        break;

    case 31:
        if (!D_FE_00105348) {
            MCPI_PowerLock__Fv();
            D_FE_00105348 = 1;
        }
        if (!MEMCARDCLIENT_MemcardIsBusy__Fb(1)) {
            if (!MEMCARDCLIENT_IsMemcardInserted__Fb(0)) {
                g_UpdateLoopState = 39;
            } else if (!MEMCARDCLIENT_HaveEnoughFreeRamToCreateSave__Fv()) {
                g_UpdateLoopState = 37;
            } else {
                FADEOVERLAY_Refresh__FUiUcUcUcb(0x80000000, 32, 32, 2, 0);
                if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
                    g_UpdateLoopState = 23;
                }
            }
        }
        break;

    case 40:
        pressed = CONTROLLER_GetButtonsPressedWithAnalog__FUi(1);
        size = MEMCARDCLIENT_GetLastEstimatedFileSize__Fv();
        sprintf(D_FE_001BEC70, GetStr__Fi(0xB02), size);
        HUDDIAG_Show__FUiPcN21(3, D_FE_001BEC70, GetStr__Fi(0x71B), GetStr__Fi(0x71D));
        HUDDIAG_Update__FUi(pressed);
        input = HUDDIAG_GetLastInput__Fv();
        if (input == DIALOG_INPUT_ACCEPT) {
            HUDDIAG_Terminate__Fb(0);
            g_UpdateLoopState = 32;
        } else if (input == DIALOG_INPUT_CANCEL) {
            HUDDIAG_Terminate__Fb(0);
            g_UpdateLoopState = 12;
        }
        break;

    case 41:
        if (!MEMCARDCLIENT_IsMemcardInserted__Fb(0)) {
            HUDDIAG_Terminate__Fb(0);
            g_UpdateLoopState = 39;
        } else {
            pressed = CONTROLLER_GetButtonsPressedWithAnalog__FUi(1);
            size = MEMCARDCLIENT_GetLastEstimatedFileSize__Fv();
            sprintf(D_FE_001BEC70, GetStr__Fi(0xB03), size);
            HUDDIAG_Show__FUiPcN21(3, D_FE_001BEC70, GetStr__Fi(0x71C), GetStr__Fi(0x71E));
            HUDDIAG_Update__FUi(pressed);
            input = HUDDIAG_GetLastInput__Fv();
            if (input == DIALOG_INPUT_ACCEPT) {
                HUDDIAG_Terminate__Fb(0);
                LEVELSTARTUP_SetState_NEWGAME_WAITING_FOR_FADE_TO_BLACK__Fv();
            } else if (input == DIALOG_INPUT_CANCEL) {
                HUDDIAG_Terminate__Fb(0);
                g_UpdateLoopState = 40;
            }
        }
        break;

    case 39:
        if (MEMCARDCLIENT_IsMemcardInserted__Fb(0)) {
            HUDDIAG_Terminate__Fb(0);
            g_UpdateLoopState = 41;
        } else {
            pressed = CONTROLLER_GetButtonsPressedWithAnalog__FUi(1);
            size = MEMCARDCLIENT_Get_Trc_FileSaveSize__Fv();
            sprintf(D_FE_001BEC70, GetStr__Fi(0xB00), size);
            HUDDIAG_Show__FUiPcN21(3, D_FE_001BEC70, GetStr__Fi(0x71C), GetStr__Fi(0x71D));
            HUDDIAG_Update__FUi(pressed);
            input = HUDDIAG_GetLastInput__Fv();
            if (input == DIALOG_INPUT_ACCEPT) {
                HUDDIAG_Terminate__Fb(0);
                g_UpdateLoopState = 32;
            } else if (input == DIALOG_INPUT_CANCEL) {
                HUDDIAG_Terminate__Fb(0);
                g_UpdateLoopState = 12;
            }
        }
        break;

    case 35:
        if (FADEOVERLAY_IsIdle__Fv()) {
            g_UpdateLoopState = 23;
        }
        break;

    case 32:
        if (pGV != 0) {
            options = pGV->options;
        }
        GLOBALVARS_Init__FP15tGLOBALVARS_ALLb((tGLOBALVARS_ALL *)pGV, 1);
        if (pGV != 0) {
            pGV->options = options;
        }
        g_UpdateLoopState = 43;
        MEMCARDCLIENT_SetMemcardFileType__F17eMEMCARD_FILETYPEb(0, 1);
        UPDATE_G_RequestAutoSaveNextLevelChange = 0;
        UPDATE_ChangeToLevel__Fib(pGV->levelId, 1);
        break;

    case 23:
        if (!MEMCARDCLIENT_MemcardIsBusy__Fb(1)) {
            if (pGV != 0) {
                options = pGV->options;
            }
            GLOBALVARS_Init__FP15tGLOBALVARS_ALLb((tGLOBALVARS_ALL *)pGV, 1);
            if (pGV != 0) {
                pGV->options = options;
            }
            MEMCARDCLIENT_SetMemcardFileType__F17eMEMCARD_FILETYPEb(0, 1);
            g_UpdateLoopState = 24;
        }
        break;

    case 24:
        MEMCARDCLIENT_RequestListSave__FiUi(0, pGV->options.language);
        g_UpdateLoopState = 25;
        break;

    case 42:
        HUDDIAG_Update__FUi(CONTROLLER_GetButtonsPressedWithAnalog__FUi(1));
        switch (HUDDIAG_GetLastInput__Fv()) {
        case DIALOG_INPUT_CANCEL:
            HUDDIAG_Terminate__Fb(0);
            MEMCARDCLIENT_ClearAbortedStatus__Fv();
            g_UpdateLoopState = 12;
            break;
        case DIALOG_INPUT_ACCEPT:
            HUDDIAG_Terminate__Fb(0);
            MEMCARDCLIENT_ClearAbortedStatus__Fv();
            g_UpdateLoopState = g_SleepErrorRetryState;
            break;
        case DIALOG_INPUT_NONE:
        default:
            HUDDIAG_ShowFor__FUi(10);
            break;
        }
        break;

    case 25:
        if (!MEMCARDCLIENT_MemcardIsBusy__Fb(1)) {
            if (MEMCARDCLIENT_IsAbortedStatus__Fb(1)) {
                g_SleepErrorRetryState = 23;
                g_UpdateLoopState = 42;
                HUDDIAG_Show__FUiPcN21(3, GetStr__Fi(0xB5B), GetStr__Fi(0x71C), GetStr__Fi(0x71D));
            } else if (MEMCARDCLIENT_ErrorFlag__Fv()) {
                g_UpdateLoopState = 27;
            } else {
                MEMCARDCLIENT_GetLastOperationUtilityStatus__Fv();
            }
        }
        break;

    case 38:
        MEMCARDCLIENT_RequestListDelete__FUi(pGV->options.language);
        g_UpdateLoopState = 36;
        break;

    case 37:
        if (!MEMCARDCLIENT_IsMemcardInserted__Fb(0)) {
            g_UpdateLoopState = 39;
        } else {
            pressed = CONTROLLER_GetButtonsPressedWithAnalog__FUi(1);
            size = MEMCARDCLIENT_Get_Trc_FileSaveSize__Fv();
            sprintf(D_FE_001BEC70, GetStr__Fi(0xBA3), size);
            HUDDIAG_Show__FUiPcN21(3, D_FE_001BEC70, GetStr__Fi(0x71C), GetStr__Fi(0x71D));
            HUDDIAG_Update__FUi(pressed);
            input = HUDDIAG_GetLastInput__Fv();
            if (input == DIALOG_INPUT_ACCEPT) {
                HUDDIAG_Terminate__Fb(0);
                MEMCARDCLIENT_RequestListDelete__FUi(pGV->options.language);
                g_UpdateLoopState = 38;
            } else if (input == DIALOG_INPUT_CANCEL) {
                g_UpdateLoopState = 40;
            }
        }
        break;

    case 36:
        if (MEMCARDCLIENT_MemcardIsBusy__Fb(1)) {
            FADEOVERLAY_Refresh__FUiUcUcUcb(0x80000000, 32, 32, 2, 0);
        } else if (MEMCARDCLIENT_IsAbortedStatus__Fb(1)) {
            g_SleepErrorRetryState = 38;
            g_UpdateLoopState = 42;
            HUDDIAG_Show__FUiPcN21(3, GetStr__Fi(0xB5D), GetStr__Fi(0x71C), GetStr__Fi(0x71D));
        } else {
            LEVELSTARTUP_SetState_NEWGAME_WAITING_FOR_FADE_TO_BLACK__Fv();
        }
        break;

    case 26:
        g_UpdateLoopState = 43;
        break;

    case 27:
        MEMCARDCLIENT_ClearError__Fv();
        HUDPROMQ_FlushQue__Fv();
        g_UpdateLoopState = 12;
        break;

    case 48:
        if (_14MemCardManager$s_singletonInstance->idle) {
            LogicsStartMemCardFirstCheck__14MemCardManager(_14MemCardManager$s_singletonInstance);
            g_UpdateLoopState = 49;
        }
        break;

    case 49:
        if (_14MemCardManager$s_singletonInstance->idle) {
            g_UpdateLoopState = 8;
        }
        break;

    case 50:
        if (_14MemCardManager$s_singletonInstance->idle) {
            LogicsStartMemCardNewGame__14MemCardManager(_14MemCardManager$s_singletonInstance);
            g_UpdateLoopState = 51;
        }
        break;

    case 52:
        if (_14MemCardManager$s_singletonInstance->idle) {
            LogicsStartMemCardLoadGame__14MemCardManager(_14MemCardManager$s_singletonInstance);
            g_UpdateLoopState = 53;
        }
        break;

    case 51:
    case 53:
        if (_14MemCardManager$s_singletonInstance->idle && !_14MemCardManager$s_singletonInstance->field_5CD) {
            g_UpdateLoopState = 12;
        }
        break;
    }

    HUDFXCYCLE_Update__FP11tHUDCYCLEFX(D_FE_00105380);
    HUDFXCYCLE_Update__FP11tHUDCYCLEFX(D_FE_001053A8);
    HUDFXCYCLE_Update__FP11tHUDCYCLEFX(D_FE_001053D0);
    g_LevelStartupMainMenu.cursorColor = HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(D_FE_00105380);

    if (D_FE_0010576C) {
        D_FE_001053F8 = 750;
        D_FE_0010576C = 0;
    }
}
