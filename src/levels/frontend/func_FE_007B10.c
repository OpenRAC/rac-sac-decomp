/* func_FE_007B10 -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the current game mode: closes its screen or lets the sounds play again.
 */

extern int g_GameMode;
extern void PAUSEMODE_Exit__Fv(void);
extern void LEVELSTARTUP_Exit__Fv(void);
extern void SCRNCHEATS_Exit__Fv(void);
extern void SOUND_PauseAll__Fb(int pause);
extern void SNDSTREAM_Pause__Fb(int pause);
extern void FADEOVERLAY_ForceBlackScreen__Fv(void);

void func_FE_007B10(void)
{
    switch (g_GameMode) {
    case 6:
        PAUSEMODE_Exit__Fv();
        break;
    case 16:
        LEVELSTARTUP_Exit__Fv();
        break;
    case 17:
        SCRNCHEATS_Exit__Fv();
        break;
    case 15:
        SOUND_PauseAll__Fb(0);
        SNDSTREAM_Pause__Fb(0);
        break;
    case 12:
        FADEOVERLAY_ForceBlackScreen__Fv();
        break;
    case 1:
        break;
    }
}
