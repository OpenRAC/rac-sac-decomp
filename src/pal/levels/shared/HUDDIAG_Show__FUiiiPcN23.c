/* HUDDIAG_Show__FUiiiPcN23 -- 932 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shows a dialog box with the given text and prompts, choosing the smallest
 * window size in which the whole text fits. The European release makes the
 * window six units wider, and for German moves the sides of the box out by three
 * more; it shows the dialog for one picture instead of two.
 */

#define GERMAN 4

typedef struct HUD_BoundingBox16 { int left, top, right, bottom; } HUD_BoundingBox16;

typedef struct tHUDCYCLEFX tHUDCYCLEFX;

typedef struct tFontPrintWindowData {
    int left, top, right;           /* 0x00 */
    int height;                     /* 0x0C */
    int pad_10;
    const char *text;               /* 0x14 */
    char pad_18[8];
    unsigned int flags;             /* 0x20 */
    short pad_24;
    short textHeight;               /* 0x26 */
    char pad_28[0x18];
} tFontPrintWindowData;

typedef struct GlobalVars {
    char pad_00[0x3C];
    int language;                   /* 0x3C */
} GlobalVars;

typedef struct DialogLayout {
    int unk_00;
    unsigned int textWidget;        /* 0x04 */
    char pad_08[0x10];
} DialogLayout;

extern GlobalVars *pGV;
extern tHUDCYCLEFX PAUSEMODE_G_CursorCycleFx[];
extern char D_FE_001B2A00[];                    /* text shown last */
extern tFontPrintWindowData D_FE_001B2A20;
extern int D_FE_000FB710;                       /* offset of the box */
extern int D_FE_000FB714;
extern unsigned int D_FE_000FB71C;              /* dialog type */
extern int D_FE_000FB720;
extern int D_FE_000FB724;
extern int D_FE_000FB728;                       /* showing */
extern char *D_FE_000FB72C;
extern char *D_FE_000FB730;
extern unsigned int D_FE_000FB73C;              /* layout in use */
extern const DialogLayout D_FE_000FB740[];

extern void HUDFXCYCLE_RefreshStay__FP11tHUDCYCLEFXQ211tHUDCYCLEFX13eSTAYINONEDIRUi(tHUDCYCLEFX *fx, int direction, unsigned int time);
extern int strncmp(const char *a, const char *b, unsigned int size);
extern char *strncpy(char *dst, const char *src, unsigned int size);
extern void HUDDIAG_ResetAndInit__Fii(int x, int y);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(tFontPrintWindowData *window);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short x, short y, short width, short height, unsigned int color);
extern void HUDDIAG_ShowFor__FUi(unsigned int frames);

static __inline__ const int *GetLanguageSetting(void)
{
    return &pGV->language;
}

static __inline__ void Offset(HUD_BoundingBox16 *box, int x, int y)
{
    box->left += x;
    box->right += x;
    box->top += y;
    box->bottom += y;
}

/* Lays the text out in the current window without showing it. */
static __inline__ void MeasureText(void)
{
    D_FE_001B2A20.flags |= 0x20;
    HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&D_FE_001B2A20);
    D_FE_001B2A20.flags &= ~0x20;
}

#define TEXT_FITS() (D_FE_001B2A20.textHeight < D_FE_001B2A20.height)
/* Moves on to the next larger layout, if there is one. */
#define NEXT_LAYOUT() (D_FE_000FB73C < 5 && (D_FE_000FB73C++, 1))

void HUDDIAG_Show__FUiiiPcN23(unsigned int type, int x, int y, char *text, char *accept, char *cancel)
{
    HUD_BoundingBox16 box;
    int changed = 0;
    int done, first;

    HUDFXCYCLE_RefreshStay__FP11tHUDCYCLEFXQ211tHUDCYCLEFX13eSTAYINONEDIRUi(PAUSEMODE_G_CursorCycleFx, 3, 1);
    if (D_FE_001B2A20.text != text || strncmp(text, D_FE_001B2A00, 32) != 0) {
        HUDDIAG_ResetAndInit__Fii(x, y);
        changed = 1;
        strncpy(D_FE_001B2A00, text, 32);
    }
    if (!D_FE_000FB728 || D_FE_000FB71C != type || changed) {
        if (!D_FE_000FB728)
            HUDSOUND_Play__F9eHUDSOUND(6);
        D_FE_000FB728 = 1;
        D_FE_000FB724 = D_FE_000FB720;
        D_FE_000FB71C = type;
        D_FE_000FB72C = accept;
        D_FE_000FB730 = cancel;
        D_FE_001B2A20.text = text;
        done = 0;
        first = 1;
        D_FE_000FB73C = 0;
        do {
            if (first || (MeasureText(), !TEXT_FITS() && NEXT_LAYOUT())) {
                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_FE_000FB740[D_FE_000FB73C].textWidget, &box, 0.0f);
                D_FE_000FB710 = x - GetCenterX__17HUD_BoundingBox16(&box);
                D_FE_000FB714 = y - GetCenterY__17HUD_BoundingBox16(&box);
                Offset(&box, D_FE_000FB710, D_FE_000FB714);
                if (*GetLanguageSetting() == GERMAN) {
                    box.left -= 3;
                    box.right += 3;
                    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&D_FE_001B2A20,
                        GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box),
                        GetWidth__17HUD_BoundingBox16(&box) + 6, GetHeight__17HUD_BoundingBox16(&box), 0x40602020);
                } else {
                    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&D_FE_001B2A20,
                        GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box),
                        GetWidth__17HUD_BoundingBox16(&box) + 6, GetHeight__17HUD_BoundingBox16(&box), 0x40602020);
                }
                D_FE_001B2A20.text = text;
                first = 0;
            } else {
                done = 1;
            }
        } while (!done && D_FE_000FB73C < 5);
        if (type == 2)
            D_FE_000FB730 = accept;
        HUDSOUND_Play__F9eHUDSOUND(6);
    }
    D_FE_001B2A20.text = text;
    HUDDIAG_ShowFor__FUi(1);
}
