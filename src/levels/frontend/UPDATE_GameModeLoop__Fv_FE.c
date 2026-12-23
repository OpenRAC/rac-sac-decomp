/* UPDATE_GameModeLoop__Fv -- 572 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs one frame of the current game mode: updates and renders the mode's screen,
 * then does the work common to all modes and carries out a pending mode change.
 * Returns the result of the mode 7 update, zero in every other mode.
 */

typedef struct GameModeState {
    int current;                            /* 0x00 */
    int next;                               /* 0x04 */
} GameModeState;

typedef struct GameModeCounter {
    int value;                              /* 0x00 */
} GameModeCounter;

typedef struct MemCardManagerRef {
    struct MemCardManager *ptr;             /* 0x00 */
} MemCardManagerRef;

extern GameModeState g_GameMode;
extern GameModeCounter D_FE_000F04B4;
extern unsigned char D_FE_000F04D1;
extern MemCardManagerRef _14MemCardManager$s_singletonInstance;

extern int UMD_isInErrorState__Fv(void);
extern void func_FE_007BA8(void);
extern void func_FE_007BC8(void);
extern void func_FE_007CC8(void);
extern void UPDATE_NormalLoop_Render__Fv(void);
extern void LEVELSTARTUP_Update__Fv(void);
extern void LEVELSTARTUP_Render__Fv(void);
extern void SCRNCHEATS_Update__Fv(void);
extern void SCRNCHEATS_Render__Fv(void);
extern void SCRNOPTSTARTUP_Update__Fv(void);
extern void SCRNOPTSTARTUP_Render__Fv(void);
extern void UPDATE_RenderBlackOverlay__Fv(void);
extern int PAUSEMODE_IsPauselessMode__Fv(void);
extern void PAUSEMODE_Update__Fv(void);
extern void PAUSEMODE_Render__Fv(void);
extern int func_FE_007F80(void);
extern void func_FE_008048(void);
extern void func_FE_008090(void);
extern void FADEOVERLAY_ForceBlackScreen__Fv(void);
extern void func_FE_0080B0(void);
extern void func_FE_0080D8(void);
extern void func_FE_0080F8(void);
extern void CONTROLLER_Update__Fv(void);
extern void func_FE_008120(void);
extern void func_FE_008A08(void);
extern void MemCardGameModeUpdate__14MemCardManager(struct MemCardManager *self);
extern void MemCardGameModeRender__14MemCardManager(struct MemCardManager *self);
extern void func_FE_008A38(void);
extern void func_FE_008B20(void);
extern void func_FE_007BD0(void);
extern void func_FE_007C70(void);
extern void MCPI_HandleMessages__Fb(int wait);
extern void func_FE_007920(void);
extern void GLOBALVARS_UpdateGlobalSoundOverride__Fv(void);
extern void VID_MovieRequestDispatch__Fv(void);

static __inline__ int IsGameInMode(int mode)
{
    return g_GameMode.current == mode;
}

int UPDATE_GameModeLoop__Fv(void)
{
    int result = 0;
    int mode;

    if (!D_FE_000F04D1) {
        D_FE_000F04D1 = 1;
    }
    mode = g_GameMode.current;
    if (UMD_isInErrorState__Fv()) {
        mode = 19;
    }
    switch (mode) {
    case 1:
        func_FE_007BA8();
        func_FE_007BC8();
        break;
    case 4:
        func_FE_007CC8();
        UPDATE_NormalLoop_Render__Fv();
        break;
    case 19:
        UPDATE_RenderBlackOverlay__Fv();
        break;
    case 6:
        if (PAUSEMODE_IsPauselessMode__Fv()) {
            func_FE_007CC8();
        }
        PAUSEMODE_Update__Fv();
        PAUSEMODE_Render__Fv();
        break;
    case 7:
        result = func_FE_007F80();
        func_FE_008048();
        break;
    case 8:
        func_FE_008090();
        FADEOVERLAY_ForceBlackScreen__Fv();
        func_FE_0080B0();
        break;
    case 9:
        func_FE_0080D8();
        func_FE_0080F8();
        break;
    case 12:
        CONTROLLER_Update__Fv();
        break;
    case 13:
        func_FE_008120();
        func_FE_008A08();
        break;
    case 15:
        MemCardGameModeUpdate__14MemCardManager(_14MemCardManager$s_singletonInstance.ptr);
        MemCardGameModeRender__14MemCardManager(_14MemCardManager$s_singletonInstance.ptr);
        break;
    case 14:
        func_FE_008A38();
        func_FE_008B20();
        break;
    case 16:
        LEVELSTARTUP_Update__Fv();
        LEVELSTARTUP_Render__Fv();
        break;
    case 17:
        SCRNCHEATS_Update__Fv();
        SCRNCHEATS_Render__Fv();
        break;
    case 18:
        SCRNOPTSTARTUP_Update__Fv();
        SCRNOPTSTARTUP_Render__Fv();
        break;
    case 10:
        func_FE_007BD0();
        func_FE_007C70();
        break;
    }
    D_FE_000F04B4.value++;
    MCPI_HandleMessages__Fb(0);
    func_FE_007920();
    GLOBALVARS_UpdateGlobalSoundOverride__Fv();
    if (!IsGameInMode(1)) {
        VID_MovieRequestDispatch__Fv();
    }
    return result;
}
