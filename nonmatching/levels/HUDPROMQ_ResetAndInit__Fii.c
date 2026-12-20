/* HUDPROMQ_ResetAndInit__Fii -- 380 bytes. FE.REL 0x03B588 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x14A; 2 of 95 words differ.
 * Only the loop-bound comparison differs: the attempt uses a different
 * temporary than retail for the comparison result at the end of the loop,
 * which also changes the branch that reads it. Mismatch class is register
 * allocation.
 *
 * Terminates the prompt HUD, clears its state, repositions the window to
 * the requested point using the bounding box, redraws the font window
 * defaults and hides the four prompt widgets.
 *
 * Reopen with the loop written as a pointer walk or with the slot count
 * taken from a different expression, since only the loop temporary differs.
 */
struct Slot_FE {
    int handle;                     /* 0x00 */
    char pad4[0x14];
};

struct Table_FE {
    int head;                       /* 0x00 */
    int target;                     /* 0x04 */
    struct Slot_FE slots[6];        /* 0x08 */
};

struct Panel_FE {
    char pad0[0x14];
    int flag;                       /* 0x14 */
};

extern struct Table_FE D_FE_000FC850;
extern struct Panel_FE D_FE_001BEAE0;
extern int D_FE_000FC824;
extern int D_FE_000FC828;
extern int D_FE_000FC83C;
extern int D_FE_000FC840;
extern int D_FE_000FC84C;

extern void HUDPROMQ_Terminate__Fb(int all);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(int id, int *rect, float f);
extern int GetCenterX__17HUD_BoundingBox16(int *rect);
extern int GetCenterY__17HUD_BoundingBox16(int *rect);
extern int GetWidth__17HUD_BoundingBox16(int *rect);
extern int GetHeight__17HUD_BoundingBox16(int *rect);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(
    struct Panel_FE *panel, short x, short y, short w, short h, unsigned int color);
extern void HUD_SetWidgetVisibility__FUib(int handle, int visible);

void HUDPROMQ_ResetAndInit__Fii(int a0, int a1)
{
    int rect[4];
    short x;
    short y;
    short w;
    short h;
    unsigned int i;

    HUDPROMQ_Terminate__Fb(0);
    D_FE_000FC83C = 0;
    D_FE_000FC840 = 0;
    D_FE_000FC84C = 0;
    D_FE_001BEAE0.flag = 0;
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_FE_000FC850.target, rect, 0.0f);
    D_FE_000FC824 = a0 - GetCenterX__17HUD_BoundingBox16(rect);
    D_FE_000FC828 = a1 - GetCenterY__17HUD_BoundingBox16(rect);
    rect[0] += D_FE_000FC824;
    rect[2] += D_FE_000FC824;
    rect[1] += D_FE_000FC828;
    rect[3] += D_FE_000FC828;
    x = GetCenterX__17HUD_BoundingBox16(rect);
    y = GetCenterY__17HUD_BoundingBox16(rect);
    w = GetWidth__17HUD_BoundingBox16(rect);
    h = GetHeight__17HUD_BoundingBox16(rect);
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&D_FE_001BEAE0, x, y, w, h, 0x40602020);
    D_FE_001BEAE0.flag = 0;
    for (i = 0; i < 4; i++) {
        HUD_SetWidgetVisibility__FUib(D_FE_000FC850.slots[i].handle, 0);
    }
}
