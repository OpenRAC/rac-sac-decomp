/* SCRNMODVENDOR_Init__Fv -- 332 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Opens the mod vendor screen: resets its state, lays out the description window,
 * hides the prompts of the other vendor screens and registers the text stream target.
 * The European release does not take the power lock here.
 */

typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int bottom;                     /* 0x0C */
} HUD_BoundingBox16;

typedef struct tFontPrintWindowData {
    char pad_00[0x20];
    unsigned int flags;             /* 0x20 */
    char pad_24[0x15];
    unsigned char autoScroll;       /* 0x39 */
} tFontPrintWindowData;

extern int D_L01_002670A4;
extern int D_L01_00266F84;
extern unsigned char D_L01_00266F91;
extern float D_L01_00266F98;
extern void *D_L01_002670A0;
extern tFontPrintWindowData D_L01_003A9B28;

extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void HUD_PromptResetAndInit__Fb(int value);
extern void HUDDIAG_Terminate__Fb(int flag);
extern void SCRNMODVENDOR_UpdateMoby__Fv(void);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short x, short y, short width, short height, unsigned int color);
extern int HUD_SetWidgetVisibility__FUib(unsigned int widget, int visible);
extern void BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(unsigned int slot, unsigned int target, unsigned char *buffer);
extern void *GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER(int slot);
extern void func_L01_0AAF88(void);

void SCRNMODVENDOR_Init__Fv(void)
{
    HUD_BoundingBox16 box;

    HUDSOUND_Play__F9eHUDSOUND(6);
    D_L01_002670A4 = 0;
    HUD_PromptResetAndInit__Fb(1);
    HUDDIAG_Terminate__Fb(1);
    D_L01_00266F91 = 0;
    D_L01_00266F84 = 1;
    D_L01_00266F98 = 0.0f;
    SCRNMODVENDOR_UpdateMoby__Fv();
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1B9, &box, 0.0f);
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(
        &D_L01_003A9B28, GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box),
        GetWidth__17HUD_BoundingBox16(&box), GetHeight__17HUD_BoundingBox16(&box), 0x40602020);
    D_L01_003A9B28.flags |= 0x840;
    D_L01_003A9B28.autoScroll = 0;
    HUD_SetWidgetVisibility__FUib(0x3A7, 0);
    HUD_SetWidgetVisibility__FUib(0x3A8, 0);
    HUD_SetWidgetVisibility__FUib(0x3A9, 0);
    HUD_SetWidgetVisibility__FUib(0x3A3, 0);
    BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(0, 6, 0);
    D_L01_002670A0 = GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER(1);
    func_L01_0AAF88();
}
