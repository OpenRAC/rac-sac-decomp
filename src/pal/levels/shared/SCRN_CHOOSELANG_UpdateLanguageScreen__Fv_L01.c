/* SCRN_CHOOSELANG_UpdateLanguageScreen__Fv -- 480 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Reads the controller for the language choice screen, which only the European release has.
 * The confirm button leaves the screen and returns to the game. A direction moves
 * the selection in the grid of flags, four columns by three rows: it wraps round at the
 * edges and steps over a cell without a language. The language of the new cell becomes the
 * language of the game at once, and its texts are loaded.
 */

#define COLUMNS 4
#define ROWS 3

typedef struct GlobalVars {
    char pad_00[0x3C];
    unsigned int language;          /* 0x3C */
} GlobalVars;

extern GlobalVars *pGV;
extern int D_PAL_L01_0025F2A0;    /* selected column */
extern int D_PAL_L01_0025F2A4;    /* selected row */

extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int context);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern unsigned int func_PAL_FE_0388F0(int column, int row);
extern int func_PAL_FE_038900(int column, int row);
extern void SCRN_CHOOSELANG_ReloadLocDatabase__Fv(void);

void SCRN_CHOOSELANG_UpdateLanguageScreen__Fv(void)
{
    unsigned int buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(1);
    int stepX;
    int stepY;

    if (buttons & 0x80) {
        HUDSOUND_Play__F9eHUDSOUND(1);
        HUDSOUND_Play__F9eHUDSOUND(2);
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        return;
    }
    stepX = 0;
    stepY = 0;
    if (buttons & 4) {
        stepY = -1;
    } else if (buttons & 8) {
        stepY = 1;
    } else if (buttons & 1) {
        stepX = -1;
    } else if (buttons & 2) {
        stepX = 1;
    }

    D_PAL_L01_0025F2A4 += stepY;
    D_PAL_L01_0025F2A0 += stepX;
    if (D_PAL_L01_0025F2A4 >= ROWS) {
        D_PAL_L01_0025F2A4 = 0;
    }
    if (D_PAL_L01_0025F2A4 < 0) {
        D_PAL_L01_0025F2A4 = ROWS - 1;
    }
    if (!func_PAL_FE_0388F0(D_PAL_L01_0025F2A0, D_PAL_L01_0025F2A4)) {
        D_PAL_L01_0025F2A4 += stepY;
    }
    if (D_PAL_L01_0025F2A0 >= COLUMNS) {
        D_PAL_L01_0025F2A0 = 0;
    }
    if (D_PAL_L01_0025F2A0 < 0) {
        D_PAL_L01_0025F2A0 = COLUMNS - 1;
    }
    if (!func_PAL_FE_0388F0(D_PAL_L01_0025F2A0, D_PAL_L01_0025F2A4)) {
        D_PAL_L01_0025F2A0 += stepX;
    }
    if (D_PAL_L01_0025F2A4 >= ROWS) {
        D_PAL_L01_0025F2A4 = 0;
    }
    if (D_PAL_L01_0025F2A4 < 0) {
        D_PAL_L01_0025F2A4 = ROWS - 1;
    }
    if (D_PAL_L01_0025F2A0 >= COLUMNS) {
        D_PAL_L01_0025F2A0 = 0;
    }
    if (D_PAL_L01_0025F2A0 < 0) {
        D_PAL_L01_0025F2A0 = COLUMNS - 1;
    }

    if (stepX != 0 || stepY != 0) {
        pGV->language = func_PAL_FE_038900(D_PAL_L01_0025F2A0, D_PAL_L01_0025F2A4);
        HUDSOUND_Play__F9eHUDSOUND(8);
        SCRN_CHOOSELANG_ReloadLocDatabase__Fv();
    }
}
