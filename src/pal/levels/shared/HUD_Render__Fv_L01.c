/* HUD_Render__Fv -- 932 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the whole HUD of a level: the registered callbacks, the debug screens
 * and debug tests that are switched on, every gauge and counter of the game,
 * the quick select, the prompts and the help text.
 */

typedef struct tCALLBACKQUEUE_DATA tCALLBACKQUEUE_DATA;

typedef struct HUD_BoundingBox16 {
    int left;                               /* 0x00 */
    int top;                                /* 0x04 */
    int right;                              /* 0x08 */
    int bottom;                             /* 0x0C */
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
    char pad_24[0x3C];
} tFontPrintWindowData;

extern unsigned char D_L01_0025C6A0;
extern unsigned char D_L01_0025C868;
extern unsigned char D_L01_0025C8C5;
extern unsigned char D_L01_0025C8C6;
extern unsigned char D_L01_0025C8C7;
extern unsigned char D_L01_0025C8C8;
extern HUD_BoundingBox16 D_L01_0025C8D0;
extern char *D_L01_0025CA40[];
extern int D_L01_0025CA58;
extern unsigned char D_L01_0025CA5C;
extern unsigned char D_L01_0025CA5D;
extern unsigned char D_L01_0025CA5E;
extern int D_L01_0025CA60;
extern tFontPrintWindowData D_L01_00329800;
extern unsigned char HUD_gRenderFont;
extern int HUD_DebugScreenId;
extern unsigned char g_CheatTurnGameHudOff;
extern unsigned char G_InQuickSelectUnpause;
extern tCALLBACKQUEUE_DATA HUD_CallbackQuePreRender[];
extern tCALLBACKQUEUE_DATA HUD_CallbackQuePostRender[];

extern int sprintf(char *out, const char *format, ...);
extern void HUD_SetRenderDefaults__Fv(void);
extern void CALLBACKQUEUE_Update__FP19tCALLBACKQUEUE_DATA(tCALLBACKQUEUE_DATA *queue);
extern void HUD_DebugScreens_Render__Fv(void);
extern void func_FE_032D60(void);
extern void func_FE_032BA0(void);
extern void HUDBOSSBAR_Refresh__FUiffUc(unsigned int name, float max, float value, unsigned char time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short x, short y, short width, short height, unsigned int color);
extern void HUD_FontPrintWindowAreaSetText__FP20tFontPrintWindowDataPc(tFontPrintWindowData *window, char *text);
extern void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(tFontPrintWindowData *window);
extern int HUD_EncodeIconId__FPA8_UcUi(unsigned char (*out)[8], unsigned int icon);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);
extern void HUD_ShowAmmoCounter__Fi(int time);
extern void HUD_ShowBoltCounter__Fi(int time);
extern void HUD_ShowHealth__Fi(int time);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern void HUD_PromptShow__FiPcN21i(int time, char *text, char *text2, char *text3, int flags);
extern void HUD_DrawScreen__FUiUif(unsigned int screen, unsigned int color, float time);
extern void HUDSNIPERRANGE_Render__Fv(void);
extern void HUD_RenderMainGameHud__Fv(void);
extern void HUDBOSSBAR_Render__Fv(void);
extern void HUDTIMERBAR_Render__Fv(void);
extern void HUDATTACKCHARGEBAR_Render__Fv(void);
extern void HUDTIMER_Render__Fv(void);
extern void HUDKILLCOUNTER_Render__Fv(void);
extern void HUDROUNDCOUNTER_Render__Fv(void);
extern void HUDMOOTATOR_Render__Fv(void);
extern void HUDGENHEALTHBAR_RenderAll__Fv(void);
extern void HUD3DHEALTHBAR_Render__Fv(void);
extern void HUDHOLOMONOCLEBATTERY_Render__Fv(void);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void SCRNQUICKSEL_QuickSelRender__Fv(void);
extern void HUD_PromptRender__Fv(void);
extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(int mode);
extern void HUDMEMCARD_Render__Fv(void);
extern void HUDHELP_Render__Fv(void);
extern void HUD_ExitHudRenderStates__Fv(void);

void HUD_Render__Fv(void)
{
    union {
        char text[256];
        HUD_BoundingBox16 box;
    } scratch;                              /* only one debug test uses it at a time */

    if (!D_L01_0025C6A0)
        return;

    HUD_SetRenderDefaults__Fv();
    CALLBACKQUEUE_Update__FP19tCALLBACKQUEUE_DATA(HUD_CallbackQuePreRender);

    if (D_L01_0025C868) {
        HUD_DebugScreens_Render__Fv();
        return;
    }

    if (D_L01_0025C8C5)
        func_FE_032D60();
    if (HUD_gRenderFont)
        func_FE_032BA0();

    if (D_L01_0025C8C6) {
        D_L01_0025C8C6 = 0;
        HUDBOSSBAR_Refresh__FUiffUc(0x166, 100.0f, 75.0f, 75);
    }

    if (D_L01_0025C8C7) {
        if (D_L01_0025C8C8) {
            D_L01_0025C8C8 = 0;
            HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(
                &D_L01_00329800,
                GetCenterX__17HUD_BoundingBox16(&D_L01_0025C8D0),
                GetCenterY__17HUD_BoundingBox16(&D_L01_0025C8D0),
                GetWidth__17HUD_BoundingBox16(&D_L01_0025C8D0),
                GetHeight__17HUD_BoundingBox16(&D_L01_0025C8D0),
                0x80FF8080);
            D_L01_00329800.flags |= 0x100;
        }
        HUD_FontPrintWindowAreaSetText__FP20tFontPrintWindowDataPc(&D_L01_00329800, D_L01_0025CA40[D_L01_0025CA58]);
        HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&D_L01_00329800);
    }

    if (D_L01_0025CA5C) {
        unsigned char icon[1][8];
        tFontPrintWindowData window;

        HUD_EncodeIconId__FPA8_UcUi(icon, 0x1F);
        sprintf(scratch.text, "this is the icon .%s. and blah.", icon);
        HUD_FontPrintLeft__FssPCc(240, 136, scratch.text);
        HUD_FontPrintCenter__FssPCc(240, 100, scratch.text);
        HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&window, 150, 150, 200, 200, 0xA0FFB000);
        window.text = scratch.text;
        HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&window);
    }

    if (D_L01_0025CA5D) {
        D_L01_0025CA5D = 0;
        HUD_ShowAmmoCounter__Fi(75);
        HUD_ShowBoltCounter__Fi(75);
        HUD_ShowHealth__Fi(75);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(2, &scratch.box, 0.0f);
    }

    if (D_L01_0025CA5E) {
        D_L01_0025CA5E = 0;
        D_L01_0025CA60 = 120;
    }
    if (D_L01_0025CA60) {
        HUD_PromptShow__FiPcN21i(2, "Testing...", "HIT TRIANGLE FOR OK", 0, 0);
        D_L01_0025CA60--;
    }

    if (HUD_DebugScreenId != 0xFFFFFFFF)
        HUD_DrawScreen__FUiUif(HUD_DebugScreenId, 0xFFFFFFFF, 0.0f);

    if (!g_CheatTurnGameHudOff) {
        HUDSNIPERRANGE_Render__Fv();
        HUD_RenderMainGameHud__Fv();
        HUDBOSSBAR_Render__Fv();
        HUDTIMERBAR_Render__Fv();
        HUDATTACKCHARGEBAR_Render__Fv();
        HUDTIMER_Render__Fv();
        HUDKILLCOUNTER_Render__Fv();
        HUDROUNDCOUNTER_Render__Fv();
        HUDMOOTATOR_Render__Fv();
        HUDGENHEALTHBAR_RenderAll__Fv();
        HUD3DHEALTHBAR_Render__Fv();
        HUDHOLOMONOCLEBATTERY_Render__Fv();
    }

    HUD_FontSetColor__FUi(0xFFFFFFFF);
    if (G_InQuickSelectUnpause)
        SCRNQUICKSEL_QuickSelRender__Fv();
    CALLBACKQUEUE_Update__FP19tCALLBACKQUEUE_DATA(HUD_CallbackQuePostRender);
    HUD_PromptRender__Fv();
    if (!UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(6))
        HUDMEMCARD_Render__Fv();
    HUDHELP_Render__Fv();
    HUD_ExitHudRenderStates__Fv();
}
