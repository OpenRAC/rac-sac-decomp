/* VID_MovieRender__Fv -- 504 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the current movie frame with its subtitle, scrolling the text up until it
 * fits its box. Ends the movie when it is over or the player skips it.
 */

typedef struct AglMovie {
    char pad_000[0x104];
    int finished;                           /* 0x104 */
} AglMovie;

typedef struct HUD_BoundingBox16 {
    int left, top, right, bottom;
} HUD_BoundingBox16;

typedef struct tFontPrintWindowData {
    int left;                               /* 0x00 */
    int top;                                /* 0x04 */
    int right;                              /* 0x08 */
    int height;                             /* 0x0C */
    char pad_10[4];
    const char *text;                       /* 0x14 */
    char pad_18[8];
    unsigned int flags;                     /* 0x20 */
    unsigned char unk_24;                   /* 0x24 */
    char pad_25;
    short textHeight;                       /* 0x26 */
    char pad_28[0x11];
    unsigned char autoScroll;               /* 0x39 */
    char pad_3A[0x1E];
} tFontPrintWindowData;

extern int D_FE_000F0120;
extern AglMovie *D_FE_000F0124;
extern unsigned int D_FE_000F04A8;
extern int gCurrentVideoLevel;
extern unsigned int gCurrentVideoId;
extern unsigned char g_CurrentSubtitleIgnoreTextColoring;
extern HUD_BoundingBox16 g_SubtitleBox;
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern void Play__8AglMovie(AglMovie *self);
extern int GetCurrentFrameNumber__C12AglMovieBase(const AglMovie *self);
extern char *SUBTITLE_FindSubtitle__FiiUiPbT3(int level, int movie, unsigned int time, unsigned char *a3, unsigned char *ignoreColoring);
extern int SUBTITLE_IsAllSpaces__FPc(char *text);
extern void HUD_SetRenderDefaults__Fv(void);
extern void HUD_ExitHudRenderStates__Fv(void);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short x, short y, short width, short height, unsigned int color);
extern void HUD_SetUseEncodedTextColorTo__Fb(int use);
extern void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(tFontPrintWindowData *window);
extern void VID_Terminate__Fv(void);

void VID_MovieRender__Fv(void)
{
    if (D_FE_000F0120 != 0 && D_FE_000F0124 != 0) {
        if (!(CONTROLLER_GetButtonsPressed__FUi(1) & 0x400) && D_FE_000F0124->finished == 0) {
            unsigned int frame;
            char *text;

            Play__8AglMovie(D_FE_000F0124);
            frame = GetCurrentFrameNumber__C12AglMovieBase(D_FE_000F0124);
            text = SUBTITLE_FindSubtitle__FiiUiPbT3(gCurrentVideoLevel, gCurrentVideoId, frame, 0,
                                                    &g_CurrentSubtitleIgnoreTextColoring);
            if (text != 0 && !SUBTITLE_IsAllSpaces__FPc(text)) {
                tFontPrintWindowData window;
                unsigned int tries;
                int fits;

                HUD_SetRenderDefaults__Fv();
                HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(
                    &window, GetCenterX__17HUD_BoundingBox16(&g_SubtitleBox),
                    GetCenterY__17HUD_BoundingBox16(&g_SubtitleBox), GetWidth__17HUD_BoundingBox16(&g_SubtitleBox),
                    GetHeight__17HUD_BoundingBox16(&g_SubtitleBox), 0x40602020);
                if (g_CurrentSubtitleIgnoreTextColoring) {
                    HUD_SetUseEncodedTextColorTo__Fb(0);
                }
                tries = D_FE_000F04A8;
                fits = 0;
                window.flags |= 0x823;
                window.text = text;
                window.autoScroll = 0;
                window.unk_24 = 0;
                do {
                    HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&window);
                    if (window.textHeight < window.height) {
                        fits = 1;
                    } else {
                        window.top -= 16;
                    }
                } while (!fits && tries-- > 0);
                window.flags &= ~0x20;
                HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&window);
                if (g_CurrentSubtitleIgnoreTextColoring) {
                    HUD_SetUseEncodedTextColorTo__Fb(1);
                }
                HUD_ExitHudRenderStates__Fv();
            }
        } else {
            VID_Terminate__Fv();
        }
    }
}
