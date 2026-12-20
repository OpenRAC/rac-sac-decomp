/* SCRNMODVENDOR_Init__Fv -- 336 bytes. LEVEL1.REL 0x0AAE38 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x2A; 8 of 84 words differ.
 * Retail loads the high address half for the global stores into a different
 * register and orders the global stores differently (the one-flag store and
 * the byte clear swap relative order); later a byte store to the window and
 * a zero argument setup are also swapped. Register allocation plus store
 * scheduling; the same operations are present.
 *
 * Resets the screen-mod vendor HUD state, queries the title window's
 * bounding box and positions the title text window from it, hides several
 * widgets, registers the background stream target and records the map
 * buffer.
 *
 * Reopen with the global assignments reordered in the source to match the
 * retail store order, or with the window pointer and byte store arranged
 * differently, and verify whether the globals belong to one struct in the
 * original, which would change how the high halves are shared.
 */
struct HUD_BoundingBox16 {
    char pad[16];
};

struct Win0D2298 {
    char pad0[0x20];
    unsigned int flags;          /* 0x20 */
    char pad24[0x15];
    unsigned char b39;           /* 0x39 */
};

extern struct Win0D2298 D_L01_003A9B28;
extern int D_L01_002670A0;
extern int D_L01_002670A4;
extern int D_L01_00266F84;
extern unsigned char D_L01_00266F91;
extern int D_L01_00266F98;

extern void MCPI_PowerLock__Fv(void);
extern void HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void HUD_PromptResetAndInit__Fb(int a);
extern void HUDDIAG_Terminate__Fb(int a);
extern void SCRNMODVENDOR_UpdateMoby__Fv(void);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, struct HUD_BoundingBox16 *box, float f);
extern int GetCenterX__17HUD_BoundingBox16(struct HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(struct HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(struct HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(struct HUD_BoundingBox16 *box);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(
    struct Win0D2298 *win, short x, short y, short w, short h, unsigned int color);
extern void HUD_SetWidgetVisibility__FUib(unsigned int id, int visible);
extern void BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(unsigned int a, unsigned int b, unsigned char *c);
extern int GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER(int slot);
extern void func_L01_0AAF88(void);

void SCRNMODVENDOR_Init__Fv(void)
{
    struct HUD_BoundingBox16 box;
    struct Win0D2298 *win;
    short x;
    short y;
    short w;
    short h;

    MCPI_PowerLock__Fv();
    HUDSOUND_Play__F9eHUDSOUND(6);
    D_L01_002670A4 = 0;
    HUD_PromptResetAndInit__Fb(1);
    HUDDIAG_Terminate__Fb(1);
    D_L01_00266F84 = 1;
    D_L01_00266F91 = 0;
    D_L01_00266F98 = 0;
    SCRNMODVENDOR_UpdateMoby__Fv();
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1B9, &box, 0.0f);
    win = &D_L01_003A9B28;
    x = GetCenterX__17HUD_BoundingBox16(&box);
    y = GetCenterY__17HUD_BoundingBox16(&box);
    w = GetWidth__17HUD_BoundingBox16(&box);
    h = GetHeight__17HUD_BoundingBox16(&box);
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(win, x, y, w, h, 0x40602020);
    win->b39 = 0;
    win->flags |= 0x840;
    HUD_SetWidgetVisibility__FUib(0x3A7, 0);
    HUD_SetWidgetVisibility__FUib(0x3A8, 0);
    HUD_SetWidgetVisibility__FUib(0x3A9, 0);
    HUD_SetWidgetVisibility__FUib(0x3A3, 0);
    BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(0, 6, 0);
    D_L01_002670A0 = GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER(1);
    func_L01_0AAF88();
}
