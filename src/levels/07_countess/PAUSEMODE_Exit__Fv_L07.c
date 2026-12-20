/* PAUSEMODE_Exit__Fv -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves pause mode: restores the weapon and the sound state, clears the
 * pause-mode flags and tears down the pause-mode screens.
 *
 * Adapted from rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_0AA880.c.
 */

typedef struct {
    char pad_00[0x04];
    unsigned int f04;           /* 0x04 */
    char pad_08[0x04];
    int f0C;                    /* 0x0C */
} PauseModeData;

struct PLAYER;

extern PauseModeData g_PauseModeData;
extern unsigned int g_GameToPauseData;
extern struct PLAYER *g_pActivePlayer;
extern int D_L07_0024C69C;

extern void SCRNQUICKSEL_RefreshNoQuickSelect__FUi(unsigned int mode);
extern void WEAPON_SetNextWeapon__FP6PLAYERUi(struct PLAYER *player, unsigned int weapon);
extern void func_L07_097F30(void);
extern void func_L07_097E78(void);
extern void SOUND_PauseAll__Fb(int flag);
extern void SNDSTREAM_Pause__Fb(int flag);
extern void PAUSEMODE_UndoControlContextChackery__Fv(void);
extern void BACKG_TEXTSTREAMER_DeInit__Fv(void);
extern void SCRNCHALLMENU_ExitPausemode__Fv(void);
extern void AnimeWoosh_RestoreDrawMobys__Fv(void);

void PAUSEMODE_Exit__Fv(void)
{
    if (g_PauseModeData.f0C != 1) {
        SCRNQUICKSEL_RefreshNoQuickSelect__FUi(0x14);
    }
    WEAPON_SetNextWeapon__FP6PLAYERUi(g_pActivePlayer, g_GameToPauseData);
    func_L07_097F30();
    func_L07_097E78();
    SOUND_PauseAll__Fb(0);
    SNDSTREAM_Pause__Fb(0);
    D_L07_0024C69C = 0;
    PAUSEMODE_UndoControlContextChackery__Fv();
    g_PauseModeData.f04 = 0;
    BACKG_TEXTSTREAMER_DeInit__Fv();
    SCRNCHALLMENU_ExitPausemode__Fv();
    AnimeWoosh_RestoreDrawMobys__Fv();
}
