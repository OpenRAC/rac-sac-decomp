/* HUD_RenderBoltCounter__Fv -- 652 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the bolt counter: its widget, the bolt icon, the amount scaled down when it
 * has many digits, and the bolt multiplier in replay mode.
 */

typedef struct HUD_MainHudElementData {
    unsigned int state;     /* 0x00 */
    char pad_04[0x14];
    unsigned int color;     /* 0x18 */
} HUD_MainHudElementData;

typedef struct HUD_BoundingBox16 {
    int left;               /* 0x0 */
    int top;                /* 0x4 */
    int right;              /* 0x8 */
    int bottom;             /* 0xC */
} HUD_BoundingBox16;

typedef struct GlobalVars {
    char pad_000[0xECC];
    int unk_ECC;            /* 0xECC */
} GlobalVars;

extern HUD_MainHudElementData HUD_BoltCounterData;
extern int HUD_g_BoltCounterAmmount;
extern float D_L01_0025CE58;
extern char D_L01_0029FB70[];
extern char D_L01_0029FBF0[];
extern GlobalVars *pGV;

extern int HUD_SetWidgetVisibility__FUib(unsigned int widget, int visible);
extern void HUD_DrawWidget3d__FUiUciifffUif(unsigned int widget, unsigned char mode, int x, int y, float scaleX, float scaleY, float angle, unsigned int color, float time);
extern void HUD_DrawScreen__FUiUif(unsigned int screen, unsigned int color, float time);
extern void HUD_DrawIconSimple__FUissUsUsUi(unsigned int icon, short x, short y, unsigned short w, unsigned short h, unsigned int color);
extern int sprintf(char *out, const char *format, ...);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_FontPrintRightScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY);
extern void HUD_FontPrintCenterScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern int GLOBALVARS_GetBoltMultiplier__Fv(void);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_DisableScissoring__Fv(void);

static __inline__ void DrawWidget(unsigned int widget)
{
    HUD_DrawWidget3d__FUiUciifffUif(widget, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void HUD_RenderBoltCounter__Fv(void)
{
    char text[16];
    HUD_BoundingBox16 box;
    float scale;
    float iconScale;
    int multiplier;
    int y;
    HUD_MainHudElementData *data = &HUD_BoltCounterData;

    switch (data->state) {
    case 2:
    case 3:
    case 5:
    case 8:
        HUD_SetWidgetVisibility__FUib(0x35B, 1);
        DrawWidget(0x35B);
        HUD_SetWidgetVisibility__FUib(0x35B, 0);
        HUD_DrawScreen__FUiUif(7, data->color, 0.0f);
        iconScale = D_L01_0025CE58 * 0.8f + 1.0f;
        HUD_DrawIconSimple__FUissUsUsUi(1, 456, 22, (int)(iconScale * 28.0f), (int)(iconScale * 22.0f), data->color);
        sprintf(text, D_L01_0029FB70, HUD_g_BoltCounterAmmount);
        scale = 0.95f;
        if (HUD_g_BoltCounterAmmount > 9999999)
            scale = 0.75f;
        else if (HUD_g_BoltCounterAmmount > 999999)
            scale = 0.85f;
        HUD_FontSetColor__FUi(data->color);
        HUD_FontPrintRightScaled__FssPCcff(430, 26, text, scale, scale);
        if (GLOBALVARS_IsInReplayMode__Fv() && pGV->unk_ECC != 8) {
            multiplier = GLOBALVARS_GetBoltMultiplier__Fv();
            sprintf(text, D_L01_0029FBF0, multiplier);
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x27, &box, 0.0f);
            HUD_FontSetColor__FUi(data->color);
            y = (unsigned int)((box.bottom - box.top) * 0.5f + box.top);
            HUD_FontPrintCenterScaled__FssPCcff(GetCenterX__17HUD_BoundingBox16(&box), y, text, 1.25f, 1.25f);
        }
        HUD_DisableScissoring__Fv();
        break;
    }
}
