/* HUDPROMQ_Show__Fiiii -- 712 bytes. FE.REL 0x03B7D0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x190; 3 of 178 words differ.
 * One store (the stepped index write-back) is placed after the float zero
 * and bounding-box pointer argument setup in the attempt, whereas retail
 * stores it before them. The rest of the function matches. Mismatch class
 * is instruction scheduling within a basic block.
 *
 * Shows a prompt message: caches the string for the message id, resets the
 * prompt window if needed, plays a sound on first display, then lays out
 * the text window step by step until the text fits, finally scheduling the
 * display time.
 *
 * Reopen with the loop restructured without the done flag, for example as a
 * while loop that exits through the same shared exit, since index, pointer
 * and increment forms were already tried.
 */
typedef struct HUDPROMQ_Step {
    int id;         /* 0x00 */
    char pad_04[20];
} HUDPROMQ_Step;

typedef struct HUDPROMQ_Window {
    char pad_00[0xC];
    int i0C;            /* 0x0C */
    char pad_10[4];
    int i14;            /* 0x14 */
    char pad_18[8];
    unsigned int flags; /* 0x20 */
    char pad_24[2];
    short s26;          /* 0x26 */
} HUDPROMQ_Window;

extern int D_FE_000FC8B0;
extern int D_FE_000FC8B4;
extern char PAUSEMODE_G_CursorCycleFx[];
extern HUDPROMQ_Window D_FE_001BEAE0;
extern int D_FE_000FC820;
extern int D_FE_000FC824;
extern int D_FE_000FC828;
extern int D_FE_000FC830;
extern int D_FE_000FC834;
extern int D_FE_000FC838;
extern int D_FE_000FC83C;
extern int D_FE_000FC840;
extern unsigned int D_FE_000FC84C;
extern HUDPROMQ_Step D_FE_000FC854[];

extern int GetStr__Fi(int id);
extern void HUDFXCYCLE_RefreshStay__FP11tHUDCYCLEFXQ211tHUDCYCLEFX13eSTAYINONEDIRUi(void *fx, int mode, unsigned int flag);
extern void HUDPROMQ_ResetAndInit__Fii(int a, int b);
extern void HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(HUDPROMQ_Window *win);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(int id, int *box, float scale);
extern int GetCenterX__17HUD_BoundingBox16(int *box);
extern int GetCenterY__17HUD_BoundingBox16(int *box);
extern int GetWidth__17HUD_BoundingBox16(int *box);
extern int GetHeight__17HUD_BoundingBox16(int *box);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(HUDPROMQ_Window *win, short x, short y,
                                                                                  short w, short h, unsigned int color);
extern void HUDPROMQ_ShowFor__FUi(unsigned int n);

void HUDPROMQ_Show__Fiiii(int a, int b, int id, int c)
{
    int rect[4];
    int saved;
    int done;

    if (D_FE_000FC8B0 != id) {
        D_FE_000FC8B4 = GetStr__Fi(id);
        D_FE_000FC8B0 = id;
    }
    HUDFXCYCLE_RefreshStay__FP11tHUDCYCLEFXQ211tHUDCYCLEFX13eSTAYINONEDIRUi(PAUSEMODE_G_CursorCycleFx, 3, 1);
    if (D_FE_001BEAE0.i14 != D_FE_000FC8B4) {
        saved = D_FE_000FC820;
        HUDPROMQ_ResetAndInit__Fii(a, b);
        D_FE_000FC820 = saved;
    }
    if (D_FE_000FC838 != 0) {
        if (D_FE_000FC83C == D_FE_000FC8B4)
            goto fin;
    } else {
        HUDSOUND_Play__F9eHUDSOUND(6);
    }
    D_FE_000FC838 = 1;
    D_FE_000FC834 = D_FE_000FC830;
    done = 0;
    D_FE_000FC83C = D_FE_000FC8B4;
    D_FE_000FC840 = GetStr__Fi(c);
    D_FE_001BEAE0.i14 = D_FE_000FC83C;
    do {
        D_FE_001BEAE0.flags |= 0x20;
        HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&D_FE_001BEAE0);
        D_FE_001BEAE0.flags &= ~0x20;
        if (D_FE_001BEAE0.s26 >= D_FE_001BEAE0.i0C) {
            D_FE_000FC84C = D_FE_000FC84C + 1;
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_FE_000FC854[D_FE_000FC84C].id, rect, 0.0f);
            D_FE_000FC824 = a - GetCenterX__17HUD_BoundingBox16(rect);
            D_FE_000FC828 = b - GetCenterY__17HUD_BoundingBox16(rect);
            rect[0] = rect[0] + D_FE_000FC824;
            rect[2] = rect[2] + D_FE_000FC824;
            rect[1] = rect[1] + D_FE_000FC828;
            rect[3] = rect[3] + D_FE_000FC828;
            HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(
                &D_FE_001BEAE0, (short)GetCenterX__17HUD_BoundingBox16(rect), (short)GetCenterY__17HUD_BoundingBox16(rect),
                (short)GetWidth__17HUD_BoundingBox16(rect), (short)GetHeight__17HUD_BoundingBox16(rect), 0x40602020);
            D_FE_001BEAE0.i14 = D_FE_000FC83C;
        } else {
            done = 1;
        }
    } while (!done && D_FE_000FC84C != 3);
    HUDSOUND_Play__F9eHUDSOUND(6);
fin:
    D_FE_001BEAE0.i14 = D_FE_000FC83C;
    HUDPROMQ_ShowFor__FUi(5);
}
