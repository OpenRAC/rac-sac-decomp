/* UPDATE_GameModeLoop__Fv -- 592 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs one frame of the current game mode: updates and renders the mode's screen,
 * then does the work common to all modes and carries out a pending mode change.
 * Returns the result of the mode 7 update, zero in every other mode.
 */

typedef struct GlobalVars {
    char pad_00[0x199D8];
    int playFrames;                         /* 0x199D8 */
} GlobalVars;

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
extern GameModeCounter D_L01_0024D624;
extern unsigned char D_L01_0024D645;
extern GlobalVars *pGV;
extern MemCardManagerRef _14MemCardManager$s_singletonInstance;

extern void SKIN_SetMirrorCull__Fb(int on);
extern int UMD_isInErrorState__Fv(void);
extern void func_L01_0262B0(void);
extern void func_L01_0262D0(void);
extern void func_L01_027890(void);
extern void func_L01_026498(void);
extern void UPDATE_NormalLoop_Render__Fv(void);
extern void WEAPONLEVELUP_Update__Fv(void);
extern void WEAPONLEVELUP_Render__Fv(void);
extern void UPDATE_RenderBlackOverlay__Fv(void);
extern int PAUSEMODE_IsPauselessMode__Fv(void);
extern void PAUSEMODE_Update__Fv(void);
extern void PAUSEMODE_Render__Fv(void);
extern int func_L01_026D10(void);
extern void func_L01_026E48(void);
extern void func_L01_026EC8(void);
extern void FADEOVERLAY_ForceBlackScreen__Fv(void);
extern void func_L01_026EF0(void);
extern void func_L01_026F18(void);
extern void func_L01_026F40(void);
extern void CONTROLLER_Update__Fv(void);
extern void func_L01_026F68(void);
extern void func_L01_027850(void);
extern void MemCardGameModeUpdate__14MemCardManager(struct MemCardManager *self);
extern void MemCardGameModeRender__14MemCardManager(struct MemCardManager *self);
extern void func_L01_027988(void);
extern void func_L01_027A70(void);
extern void func_L01_0262D8(void);
extern void func_L01_026378(void);
extern void CHEAT_UpdateZoniSkinUnlocker__Fv(void);
extern void CHEAT_UpdateDallasChalice__Fv(void);
extern void MCPI_HandleMessages__Fb(int wait);
extern void func_L01_025FE8(void);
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

    SKIN_SetMirrorCull__Fb(0);
    if (!D_L01_0024D645) {
        D_L01_0024D645 = 1;
    }
    mode = g_GameMode.current;
    if (UMD_isInErrorState__Fv()) {
        mode = 16;
    }
    switch (mode) {
    case 1:
        func_L01_0262B0();
        func_L01_0262D0();
        break;
    case 11:
        func_L01_027890();
        break;
    case 4:
        func_L01_026498();
        UPDATE_NormalLoop_Render__Fv();
        pGV->playFrames++;
        break;
    case 5:
        WEAPONLEVELUP_Update__Fv();
        WEAPONLEVELUP_Render__Fv();
        pGV->playFrames++;
        break;
    case 16:
        UPDATE_RenderBlackOverlay__Fv();
        break;
    case 6:
        if (PAUSEMODE_IsPauselessMode__Fv()) {
            func_L01_026498();
        }
        PAUSEMODE_Update__Fv();
        PAUSEMODE_Render__Fv();
        break;
    case 7:
        result = func_L01_026D10();
        func_L01_026E48();
        break;
    case 8:
        func_L01_026EC8();
        FADEOVERLAY_ForceBlackScreen__Fv();
        func_L01_026EF0();
        break;
    case 9:
        func_L01_026F18();
        func_L01_026F40();
        break;
    case 12:
        CONTROLLER_Update__Fv();
        break;
    case 13:
        func_L01_026F68();
        func_L01_027850();
        break;
    case 15:
        MemCardGameModeUpdate__14MemCardManager(_14MemCardManager$s_singletonInstance.ptr);
        MemCardGameModeRender__14MemCardManager(_14MemCardManager$s_singletonInstance.ptr);
        break;
    case 14:
        func_L01_027988();
        func_L01_027A70();
        break;
    case 10:
        func_L01_0262D8();
        func_L01_026378();
        break;
    }
    D_L01_0024D624.value++;
    CHEAT_UpdateZoniSkinUnlocker__Fv();
    CHEAT_UpdateDallasChalice__Fv();
    MCPI_HandleMessages__Fb(0);
    func_L01_025FE8();
    GLOBALVARS_UpdateGlobalSoundOverride__Fv();
    if (!IsGameInMode(1)) {
        VID_MovieRequestDispatch__Fv();
    }
    return result;
}
