/* func_L01_026220 -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the current game mode: closes its screen or lets the sounds play again.
 */

extern int g_GameMode;
extern int D_L01_0024D630;
extern void SCRNQUICKSEL_RefreshNoQuickSelect__FUi(unsigned int frames);
extern void PAUSEMODE_Exit__Fv(void);
extern void SOUND_PauseAll__Fb(int pause);
extern void SNDSTREAM_Pause__Fb(int pause);
extern void FADEOVERLAY_ForceBlackScreen__Fv(void);

void func_L01_026220(void)
{
    switch (g_GameMode) {
    case 1:
        SCRNQUICKSEL_RefreshNoQuickSelect__FUi(20);
        break;
    case 11:
        D_L01_0024D630 = 0;
        break;
    case 6:
        PAUSEMODE_Exit__Fv();
        break;
    case 15:
        SOUND_PauseAll__Fb(0);
        SNDSTREAM_Pause__Fb(0);
        break;
    case 12:
        FADEOVERLAY_ForceBlackScreen__Fv();
        break;
    }
}
