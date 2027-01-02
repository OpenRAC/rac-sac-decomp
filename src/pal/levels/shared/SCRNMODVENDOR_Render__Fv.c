/* SCRNMODVENDOR_Render__Fv -- 1204 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the mod vendor screen: the menu of weapons, the description of the selected mod,
 * its price against the player's bolts and the prompts to buy or leave.
 * The 'not available' prompt is written in two branches with the same body, the data of
 * the weapon and two boxes are fetched without being used, and the clip box is passed on
 * without being filled; the retail code does all of this too.
 */

struct GADGET_Data;

typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int bottom;                     /* 0x0C */
} HUD_BoundingBox16;

typedef struct tFontPrintWindowData {
    char pad_00[0x14];
    const char *text;               /* 0x14 */
    char pad_18[0x24];
} tFontPrintWindowData;

typedef struct tICONHORMENU {
    char pad_00[0x14];
    int mode;                       /* 0x14 */
} tICONHORMENU;

typedef struct VendorItem {
    char pad_00[0x24];
    unsigned int gadget;            /* 0x24 */
} VendorItem;

typedef struct GADGET_ModDef {
    char pad_00[0x14];
    int description;                /* 0x14 */
} GADGET_ModDef;

typedef struct GlobalVars {
    char pad_000[0xEC8];
    unsigned int bolts;             /* 0xEC8 */
} GlobalVars;

extern tICONHORMENU D_L01_003A9A48;
extern tFontPrintWindowData D_L01_003A9B28;
extern VendorItem *D_L01_002670A8;
extern int D_L01_00266F94;
extern float D_L01_00266F98;
extern unsigned int D_L01_00266F8C;
extern unsigned char D_L01_00266F88;
extern unsigned char D_L01_00266F90;
extern unsigned char D_L01_00266F92;
extern const char D_L01_002A0250[];
extern GlobalVars *pGV;

extern void HUD_FontSetColor__FUi(unsigned int color);
extern VendorItem *ICONHORMENU_GetCurrentItemNode__FP12tICONHORMENU(tICONHORMENU *menu);
extern int ICONHORMENU_IsScrolling__FP12tICONHORMENU(tICONHORMENU *menu);
extern void ICONHORMENU_Render__FP12tICONHORMENU(tICONHORMENU *menu);
extern int HUD_SetWidgetVisibility__FUib(unsigned int widget, int visible);
extern void HUD_DrawScreen__FUiUif(unsigned int screen, unsigned int color, float time);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern char *GetStr__Fi(int id);
extern char *strncpy(char *dst, const char *src, unsigned int size);
extern int sprintf(char *out, const char *format, ...);
extern void LOCDBASE_StringToNUpper__FPcUi(char *text, unsigned int size);
extern void HUD_FontPrintCenterScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintRight__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(tFontPrintWindowData *window);
extern void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(tFontPrintWindowData *window);
extern void HUD_SetScissoring__FP17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_DisableScissoring__Fv(void);
extern void HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(unsigned int icon, HUD_BoundingBox16 *box, unsigned int color);
extern void HUD_SetUseEncodedTextColorTo__Fb(int use);
extern int BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(unsigned int slot, HUD_BoundingBox16 *box, unsigned int color);
extern unsigned int func_L01_0AA390(void);
extern GADGET_ModDef *GADGET_GetModDef__FUi(unsigned int mod);
extern struct GADGET_Data *GADGET_GetDataDef__FUi(unsigned int gadget);

/* Prints a string in capitals, enlarged and centred in a box. */
#define PRINT_UPPER(box, string) { \
    char message[256]; \
    strncpy(message, (string), 255); \
    LOCDBASE_StringToNUpper__FPcUi(message, 32); \
    HUD_FontPrintCenterScaled__FssPCcff(GetCenterX__17HUD_BoundingBox16(box), (box)->bottom, message, 1.2f, 1.2f); \
}

/* Draws the description of the current weapon's mod and what can be done with it. */
static __inline__ void DrawModInfo(VendorItem *item, const unsigned char *known, HUD_BoundingBox16 *box)
{
    if (item != 0) {
        HUD_BoundingBox16 area;

        GADGET_GetDataDef__FUi(item->gadget);
        if (*known) {
            HUD_SetUseEncodedTextColorTo__Fb(0);
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1BA, &area, 0.0f);
            HUD_SetUseEncodedTextColorTo__Fb(1);
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1C3, box, 0.0f);
            BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(0, box, 0xFFFFFFFF);
        }
        if (*known && D_L01_00266F92) {
            if (D_L01_00266F88) {
                HUD_FontPrintLeft__FssPCc(box->left, box->bottom, GetStr__Fi(0x6CA));
            } else {
                HUD_FontPrintLeft__FssPCc(box->left, box->bottom, GetStr__Fi(0x6B3));
                HUD_FontSetColor__FUi(0xFF0000D0);
                HUD_FontPrintLeft__FssPCc(box->left + 18, box->bottom, GetStr__Fi(0x6CB));
                HUD_FontSetColor__FUi(0xFFFFFFFF);
            }
        } else {
            HUD_FontPrintLeft__FssPCc(box->left, box->bottom, GetStr__Fi(0x6B3));
            HUD_FontSetColor__FUi(0xFF0000D0);
            HUD_FontPrintLeft__FssPCc(box->left + 18, box->bottom, GetStr__Fi(0x6CB));
            HUD_FontSetColor__FUi(0xFFFFFFFF);
        }
    }
}

void SCRNMODVENDOR_Render__Fv(void)
{
    char text[256];
    HUD_BoundingBox16 box;
    HUD_BoundingBox16 clip;
    VendorItem *item;
    unsigned int color;

    text[0] = 0;
    HUD_FontSetColor__FUi(0xFFFFFFFF);
    item = ICONHORMENU_GetCurrentItemNode__FP12tICONHORMENU(&D_L01_003A9A48);
    HUD_SetWidgetVisibility__FUib(0x3B1, 0);
    HUD_SetWidgetVisibility__FUib(0x3B2, 0);
    HUD_DrawScreen__FUiUif(0x2B, 0xFFFFFFFF, 0.0f);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1B6, &box, 0.0f);
    if (item == 0) {
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1CD, &box, 0.0f);
        PRINT_UPPER(&box, GetStr__Fi(0x718))
    }
    if (D_L01_00266F98 == 1.0f && item != 0) {
        int mode = D_L01_003A9A48.mode;
        unsigned int mod = func_L01_0AA390();

        if (mod != 0) {
            GADGET_ModDef *def = GADGET_GetModDef__FUi(mod);

            if (def != 0) {
                D_L01_003A9B28.text = GetStr__Fi(def->description);
            }
        }
        if (D_L01_002670A8 != item || D_L01_00266F94 != mode) {
            HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(&D_L01_003A9B28);
            D_L01_00266F94 = mode;
            D_L01_002670A8 = item;
        }
        if (!ICONHORMENU_IsScrolling__FP12tICONHORMENU(&D_L01_003A9A48)) {
            HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&D_L01_003A9B28);
        }
    }
    if (D_L01_00266F98 != 1.0f) {
        HUD_SetScissoring__FP17HUD_BoundingBox16(&clip);
    }
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1CE, &box, 0.0f);
    HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom, GetStr__Fi(0x702));
    ICONHORMENU_Render__FP12tICONHORMENU(&D_L01_003A9A48);
    HUD_DisableScissoring__Fv();
    if (D_L01_00266F98 != 1.0f) {
        HUD_SetScissoring__FP17HUD_BoundingBox16(&clip);
    }
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1B5, &box, 0.0f);
    HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(1, &box, 0xFFFFFFFF);
    color = 0xFF0000D0;
    if (pGV->bolts >= D_L01_00266F8C) {
        color = 0xFFFFFFFF;
    }
    HUD_FontSetColor__FUi(color);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1B8, &box, 0.0f);
    sprintf(text, D_L01_002A0250, GetStr__Fi(0x6FF), pGV->bolts);
    HUD_FontPrintRight__FssPCc(box.right, box.bottom, text);
    HUD_FontSetColor__FUi(0xFFFFFFFF);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1B6, &box, 0.0f);
    DrawModInfo(item, &D_L01_00266F90, &box);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1B3, &box, 0.0f);
    HUD_DisableScissoring__Fv();
}
