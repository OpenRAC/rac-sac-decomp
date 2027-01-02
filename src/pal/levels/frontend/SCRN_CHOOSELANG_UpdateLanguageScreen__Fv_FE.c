/* SCRN_CHOOSELANG_UpdateLanguageScreen__Fv -- 484 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Reads the controller for the language choice screen, which only the European release has.
 * The confirm button leaves the screen: the front end fades out and goes on with its start.
 * A direction moves the selection in the grid of flags, four columns by three rows: it wraps
 * round at the edges and steps over a cell without a language. The language of the new cell
 * becomes the language of the game at once, and its texts are loaded.
 */

#define COLUMNS 4
#define ROWS 3

typedef struct GlobalVars {
    char pad_00[0x3C];
    unsigned int language;          /* 0x3C */
} GlobalVars;

extern GlobalVars *pGV;
extern int g_UpdateLoopState;
extern int g_PostFade;
extern int g_RenderWhileFading;
extern int D_PAL_FE_000FC080;    /* selected column */
extern int D_PAL_FE_000FC084;    /* selected row */

extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int context);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern unsigned int func_PAL_FE_0388F0(int column, int row);
extern int func_PAL_FE_038900(int column, int row);
extern void SCRN_CHOOSELANG_ReloadLocDatabase__Fv(void);

void SCRN_CHOOSELANG_UpdateLanguageScreen__Fv(void)
{
    unsigned int buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(1);
    int stepX;
    int stepY;

    if (buttons & 0x80) {
        g_UpdateLoopState = 5;
        g_PostFade = 48;
        g_RenderWhileFading = 4;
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

    D_PAL_FE_000FC084 += stepY;
    D_PAL_FE_000FC080 += stepX;
    if (D_PAL_FE_000FC084 >= ROWS) {
        D_PAL_FE_000FC084 = 0;
    }
    if (D_PAL_FE_000FC084 < 0) {
        D_PAL_FE_000FC084 = ROWS - 1;
    }
    if (!func_PAL_FE_0388F0(D_PAL_FE_000FC080, D_PAL_FE_000FC084)) {
        D_PAL_FE_000FC084 += stepY;
    }
    if (D_PAL_FE_000FC080 >= COLUMNS) {
        D_PAL_FE_000FC080 = 0;
    }
    if (D_PAL_FE_000FC080 < 0) {
        D_PAL_FE_000FC080 = COLUMNS - 1;
    }
    if (!func_PAL_FE_0388F0(D_PAL_FE_000FC080, D_PAL_FE_000FC084)) {
        D_PAL_FE_000FC080 += stepX;
    }
    if (D_PAL_FE_000FC084 >= ROWS) {
        D_PAL_FE_000FC084 = 0;
    }
    if (D_PAL_FE_000FC084 < 0) {
        D_PAL_FE_000FC084 = ROWS - 1;
    }
    if (D_PAL_FE_000FC080 >= COLUMNS) {
        D_PAL_FE_000FC080 = 0;
    }
    if (D_PAL_FE_000FC080 < 0) {
        D_PAL_FE_000FC080 = COLUMNS - 1;
    }

    if (stepX != 0 || stepY != 0) {
        pGV->language = func_PAL_FE_038900(D_PAL_FE_000FC080, D_PAL_FE_000FC084);
        HUDSOUND_Play__F9eHUDSOUND(8);
        SCRN_CHOOSELANG_ReloadLocDatabase__Fv();
    }
}
