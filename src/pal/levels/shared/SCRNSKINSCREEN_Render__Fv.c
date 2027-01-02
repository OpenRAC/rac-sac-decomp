/* SCRNSKINSCREEN_Render__Fv -- 1196 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the skin selection screen: title, help line, price, bolt count, the
 * menu and the skin preview.
 */

typedef struct {
    int left;               /* 0x00 */
    int top;                /* 0x04 */
    int right;              /* 0x08 */
    int bottom;             /* 0x0C */
} HUD_BoundingBox16;

typedef struct {
    char pad_00[0x199D4];
    unsigned int ownedSkins; /* 0x199D4 */
} GlobalVars;

typedef struct {
    char pad_00[0xD0];
    int skin;               /* 0xD0 */
    unsigned int price;     /* 0xD4 */
} SkinMenuItem;

typedef struct {
    unsigned int id[5];
} HelpLineIds;

extern GlobalVars *pGV;
extern char D_L01_003A95D8[];
extern int D_L01_00264FC8;
extern float D_L01_00264FC0;
extern const HelpLineIds D_L01_002A0688;
extern const char D_L01_002A06A0[];
extern const char D_L01_002A06A8[];

extern void HUD_DrawScreen__FUiUif(unsigned int screen, unsigned int color, float time);
extern void *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(void *menu);
extern unsigned int GLOBALVARS_GetPlayerTitaniumBoltCount__Fv(void);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern char *GetStr__Fi(int id);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintRight__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintLeftScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern int SCRNSKINSCREEN_CurrentPlayerDummySkinForm__Fv(void);
extern int SCRNSKINSCREEN_IsLevelAllowSkinChange__Fv(void);
extern void SCRNSKINSCREEN_RenderSkinMoby__Ff(float dt);
extern int HUD_CalcHelpLineParamsLeft__FPfPUiPCUiUiT0Ui(float *scale, unsigned int *xs, const unsigned int *ids, unsigned int width, float *out, unsigned int left);
extern int sprintf(char *out, const char *format, ...);
extern void HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(unsigned int icon, HUD_BoundingBox16 *box, unsigned int color);
extern int HUD_GetUseEncodedTextColorStatus__Fv(void);
extern void HUD_SetUseEncodedTextColorTo__Fb(int use);
extern void PAUSEMENU_Render__FP10tPAUSEMENU(void *menu);

static __inline__ int HasFlag(unsigned int flag, unsigned int mask)
{
    return (mask & flag) != 0;
}

void SCRNSKINSCREEN_Render__Fv(void)
{
    HUD_BoundingBox16 box;
    char text[0x40];
    unsigned int color = 0xFFFFFFFF;
    SkinMenuItem *item;
    unsigned int bolts;
    int owned;
    int encoded;
    unsigned int i;

    HUD_DrawScreen__FUiUif(0x2D, 0xFFFFFFFF, 0.0f);
    item = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(D_L01_003A95D8);
    bolts = GLOBALVARS_GetPlayerTitaniumBoltCount__Fv();
    owned = HasFlag(1 << item->skin, pGV->ownedSkins);

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1E1, &box, 0.0f);
    HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom, GetStr__Fi(0x770));
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1DC, &box, 0.0f);
    {
        HelpLineIds help = D_L01_002A0688;
        unsigned int xs[4];
        float scale;

        if (D_L01_00264FC8 == SCRNSKINSCREEN_CurrentPlayerDummySkinForm__Fv()) {
            if (owned) {
                help.id[2] = 0x6C5;
            } else {
                if (bolts < item->price) {
                    HUD_FontSetColor__FUi(0xFF808080);
                    color = 0xFF808080;
                }
                help.id[2] = 0x6CA;
            }
        } else {
            color = 0xFF808080;
            if (!owned && bolts >= item->price) {
                color = 0xFFFFFFFF;
            }
            help.id[2] = owned ? 0x6C5 : 0x6CA;
        }

        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x17F, &box, 0.0f);
        box.right = 470;
        box.left = 10;
        HUD_CalcHelpLineParamsLeft__FPfPUiPCUiUiT0Ui(&scale, xs, help.id, GetWidth__17HUD_BoundingBox16(&box), 0, box.left);
        for (i = 0; i < 4; i++) {
            if (i == 2) {
                if (help.id[2] == 0x6C5 && !SCRNSKINSCREEN_IsLevelAllowSkinChange__Fv()) {
                    color = 0xFF808080;
                }
                HUD_FontSetColor__FUi(color);
            } else {
                HUD_FontSetColor__FUi(0xFFFFFFFF);
            }
            HUD_FontPrintLeftScaled__FssPCcff(xs[i], box.bottom, GetStr__Fi(help.id[i]), scale, scale);
        }
    }

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1D9, &box, 0.0f);
    HUD_FontPrintLeft__FssPCc(box.left, box.bottom, GetStr__Fi(0x6F9));
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1DA, &box, 0.0f);
    sprintf(text, D_L01_002A06A0, item->price);
    HUD_FontPrintRight__FssPCc(box.right, box.bottom, text);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1DB, &box, 0.0f);
    HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(1, &box, 0xFFFFFFFF);

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1E3, &box, 0.0f);
    sprintf(text, D_L01_002A06A8, GetStr__Fi(0x774));
    encoded = HUD_GetUseEncodedTextColorStatus__Fv();
    HUD_SetUseEncodedTextColorTo__Fb(0);
    HUD_FontPrintLeft__FssPCc(box.left, box.bottom, text);
    HUD_SetUseEncodedTextColorTo__Fb(encoded);
    HUD_FontSetColor__FUi(bolts >= item->price || owned ? 0xFFFFFFFF : 0xFF0000D0);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1E5, &box, 0.0f);
    sprintf(text, D_L01_002A06A0, bolts);
    HUD_FontPrintRight__FssPCc(box.right, box.bottom, text);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1E4, &box, 0.0f);
    HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(1, &box, 0xFFFFFFFF);
    HUD_FontSetColor__FUi(0xFFFFFFFF);

    HUD_SetUseEncodedTextColorTo__Fb(0);
    PAUSEMENU_Render__FP10tPAUSEMENU(D_L01_003A95D8);
    HUD_SetUseEncodedTextColorTo__Fb(1);
    SCRNSKINSCREEN_RenderSkinMoby__Ff(D_L01_00264FC0);
}
