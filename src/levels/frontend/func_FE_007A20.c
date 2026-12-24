/* func_FE_007A20 -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters the current game mode: starts its screen or pauses the sounds, then keeps the
 * parameter of the mode change as the last one.
 * The parameter `mode` is ignored.
 */

typedef struct GameMode {
    int mode;
    int previous;
    int param;
} GameMode;

extern GameMode g_GameMode;
extern int D_FE_000F04AC;
extern int D_FE_000F04BC;
extern void PAUSEMODE_InitAtGameResetData__Fv(void);
extern void PAUSEMODE_Init__FUi(unsigned int page);
extern void LEVELSTARTUP_Init__Fi(int kind);
extern void SCRNCHEATS_Init__Fv(void);
extern void SOUND_PauseAll__Fb(int pause);
extern void SNDSTREAM_Pause__Fb(int pause);

void func_FE_007A20(int mode)
{
    switch (g_GameMode.mode) {
    case 1:
        PAUSEMODE_InitAtGameResetData__Fv();
        break;
    case 6:
        PAUSEMODE_Init__FUi(g_GameMode.param);
        break;
    case 7:
        if (D_FE_000F04AC == -1)
            D_FE_000F04AC = g_GameMode.param;
        break;
    case 16:
        if (g_GameMode.param == 0)
            g_GameMode.param = 3;
        LEVELSTARTUP_Init__Fi(g_GameMode.param);
        break;
    case 17:
        SCRNCHEATS_Init__Fv();
        break;
    case 15:
        SOUND_PauseAll__Fb(1);
        SNDSTREAM_Pause__Fb(1);
        break;
    }
    D_FE_000F04BC = g_GameMode.param;
    g_GameMode.param = 0;
}
