/* HUD_PromptUpdate__FUi -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the prompt on screen down, closes it at the end, and turns the
 * buttons pressed into the player's answer once its delay is over.
 */

extern int D_L01_0025CBF0;              /* updates left */
extern unsigned int D_L01_0025CBF4;     /* kind of prompt */
extern int D_L01_0025CBFC;              /* delay before buttons count */
extern int D_L01_0025CC0C;              /* answer */

extern void HUD_PromptTerminate__Fb(int accepted);
extern void SCRNQUICKSEL_RefreshNoQuickSelect__FUi(unsigned int frames);
extern void PLAYER_RefreshActionButtonsDebounce__Fv(void);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);

void HUD_PromptUpdate__FUi(unsigned int buttons)
{
    D_L01_0025CC0C = 0;
    if (D_L01_0025CBF0 != 0) {
        if (--D_L01_0025CBF0 == 0) {
            HUD_PromptTerminate__Fb(0);
        } else {
            if (D_L01_0025CBF4 == 0) {
                SCRNQUICKSEL_RefreshNoQuickSelect__FUi(20);
            }
            if (D_L01_0025CBFC != 0) {
                D_L01_0025CBFC--;
            } else {
                switch (D_L01_0025CBF4) {
                case 0:
                case 1:
                    break;
                case 2:
                    if (buttons & 0x10) {
                        PLAYER_RefreshActionButtonsDebounce__Fv();
                        D_L01_0025CC0C = 1;
                        HUDSOUND_Play__F9eHUDSOUND(1);
                    }
                    break;
                case 3:
                    if (buttons & 0x10) {
                        PLAYER_RefreshActionButtonsDebounce__Fv();
                        D_L01_0025CC0C = 2;
                    } else if (buttons & 0x80) {
                        PLAYER_RefreshActionButtonsDebounce__Fv();
                        D_L01_0025CC0C = 1;
                    }
                    break;
                }
            }
        }
    }
}
