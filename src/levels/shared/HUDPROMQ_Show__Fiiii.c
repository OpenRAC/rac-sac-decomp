/* HUDPROMQ_Show__Fiiii -- 712 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows a prompt message at a screen position with the caption of its button. The
 * string of the message is looked up when the message changes. A message that is
 * not on screen yet plays a sound and is laid out with a larger and larger window
 * until the text fits, or until the last window size is reached.
 */

typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int bottom;                     /* 0x0C */
} HUD_BoundingBox16;

typedef struct PromptWindowSize {
    int element;                    /* 0x00 */
    char pad_04[0x14];
} PromptWindowSize;

typedef struct tFontPrintWindowData {
    char pad_00[0xC];
    int height;                     /* 0x0C */
    char pad_10[4];
    int text;                       /* 0x14 */
    char pad_18[8];
    unsigned int flags;             /* 0x20 */
    char pad_24[2];
    short textHeight;               /* 0x26 */
} tFontPrintWindowData;

/* The queue's variables, one object each. */
typedef struct PromptInt {
    int value;                      /* 0x00 */
} PromptInt;

typedef struct PromptIndex {
    int value;                      /* 0x00 */
} PromptIndex;

typedef struct PromptWindow {
    tFontPrintWindowData print;     /* 0x00 */
} PromptWindow;

struct tHUDCYCLEFX;
extern struct tHUDCYCLEFX PAUSEMODE_G_CursorCycleFx;
extern PromptInt D_FE_000FC8B0;
extern PromptInt D_FE_000FC8B4;
extern PromptWindow D_FE_001BEAE0;
extern PromptInt D_FE_000FC820;
extern PromptInt D_FE_000FC824;
extern PromptInt D_FE_000FC828;
extern PromptInt D_FE_000FC830;
extern PromptInt D_FE_000FC834;
extern PromptInt D_FE_000FC838;
extern PromptInt D_FE_000FC83C;
extern PromptInt D_FE_000FC840;
extern PromptIndex D_FE_000FC84C;
extern const PromptWindowSize D_FE_000FC854[];
extern int GetStr__Fi(int message);

extern void HUDFXCYCLE_RefreshStay__FP11tHUDCYCLEFXQ211tHUDCYCLEFX13eSTAYINONEDIRUi(
    struct tHUDCYCLEFX *fx, int direction, unsigned int time);

extern void HUDPROMQ_ResetAndInit__Fii(int x, int y);
extern void HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(tFontPrintWindowData *window);

extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(int element, HUD_BoundingBox16 *box,
                                                         float scale);

extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);

extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(
    tFontPrintWindowData *window, short x, short y, short width, short height, unsigned int color);

extern void HUDPROMQ_ShowFor__FUi(unsigned int seconds);

static __inline__ const PromptWindowSize *GetWindowSize(void)
{
    return &D_FE_000FC854[D_FE_000FC84C.value];
}

void HUDPROMQ_Show__Fiiii(int x, int y, int message, int button)
{
    HUD_BoundingBox16 box;
    int state;
    int fits;

    if (D_FE_000FC8B0.value != message) {
        D_FE_000FC8B4.value = GetStr__Fi(message);
        D_FE_000FC8B0.value = message;
    }
    HUDFXCYCLE_RefreshStay__FP11tHUDCYCLEFXQ211tHUDCYCLEFX13eSTAYINONEDIRUi(
        &PAUSEMODE_G_CursorCycleFx, 3, 1);
    if (D_FE_001BEAE0.print.text != D_FE_000FC8B4.value) {
        state = D_FE_000FC820.value;
        HUDPROMQ_ResetAndInit__Fii(x, y);
        D_FE_000FC820.value = state;
    }
    if (D_FE_000FC838.value != 0) {
        if (D_FE_000FC83C.value == D_FE_000FC8B4.value)
            goto show;
    } else {
        HUDSOUND_Play__F9eHUDSOUND(6);
    }
    D_FE_000FC838.value = 1;
    D_FE_000FC834.value = D_FE_000FC830.value;
    fits = 0;
    D_FE_000FC83C.value = D_FE_000FC8B4.value;
    D_FE_000FC840.value = GetStr__Fi(button);
    D_FE_001BEAE0.print.text = D_FE_000FC83C.value;
    do {
        D_FE_001BEAE0.print.flags |= 0x20;
        HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&D_FE_001BEAE0.print);
        D_FE_001BEAE0.print.flags &= ~0x20;
        if (D_FE_001BEAE0.print.textHeight >= D_FE_001BEAE0.print.height) {
            D_FE_000FC84C.value = D_FE_000FC84C.value + 1;
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(GetWindowSize()->element, &box, 0.0f);
            D_FE_000FC824.value = x - GetCenterX__17HUD_BoundingBox16(&box);
            D_FE_000FC828.value = y - GetCenterY__17HUD_BoundingBox16(&box);
            box.left = box.left + D_FE_000FC824.value;
            box.right = box.right + D_FE_000FC824.value;
            box.top = box.top + D_FE_000FC828.value;
            box.bottom = box.bottom + D_FE_000FC828.value;
            HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(
                &D_FE_001BEAE0.print, (short)GetCenterX__17HUD_BoundingBox16(&box),
                (short)GetCenterY__17HUD_BoundingBox16(&box),
                (short)GetWidth__17HUD_BoundingBox16(&box),
                (short)GetHeight__17HUD_BoundingBox16(&box), 0x40602020);
            D_FE_001BEAE0.print.text = D_FE_000FC83C.value;
        } else {
            fits = 1;
        }
    } while (!fits && D_FE_000FC84C.value != 3);
    HUDSOUND_Play__F9eHUDSOUND(6);
show:
    D_FE_001BEAE0.print.text = D_FE_000FC83C.value;
    HUDPROMQ_ShowFor__FUi(5);
}
