/* SCRNINVENTORY_Render__Fv -- 3440 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the inventory screen: the frame and title, the panel of the current
 * mode (item details with ammunition, experience and mods, the description
 * text, or the eight quick select slots) and the grid of items with its cursor.
 * The European release gives the name of the item five more units of height and a
 * smaller text in the languages 9 and 11.
 */

typedef struct HUD_BoundingBox16 {
    int left;                               /* 0x00 */
    int top;                                /* 0x04 */
    int right;                              /* 0x08 */
    int bottom;                             /* 0x0C */
} HUD_BoundingBox16;

typedef struct tFontPrintWindowData {
    int left, top, right, bottom;           /* 0x00 */
    short marginX, marginY;                 /* 0x10 */
    const char *text;                       /* 0x14 */
    char pad_18[8];
    unsigned int flags;                     /* 0x20 */
    char pad_24[0x25];
    unsigned char field_49;                 /* 0x49 */
    char pad_4A[0xA];
} tFontPrintWindowData;

typedef struct ItemDef {
    char pad_00[0x20];
    unsigned int color;                     /* 0x20 */
    char pad_24[8];
    unsigned int icon;                      /* 0x2C */
    char pad_30[4];
    int maxXP;                              /* 0x34 */
    char pad_38[8];
    int maxAmmo;                            /* 0x40 */
} ItemDef;

typedef struct GadgetData {
    char pad_00[0x10];
    ItemDef *levelDefs[8];                  /* 0x10 */
    char pad_30[0x2C];
    unsigned int level;                     /* 0x5C */
    int ammo;                               /* 0x60 */
    int xp;                                 /* 0x64 */
} GadgetData;

typedef struct GadgetState {
    char pad_00[0x44];
    int field_44;                           /* 0x44 */
} GadgetState;

typedef struct PLAYER {
    char pad_00[0x574];
    GadgetState *gadgets;                   /* 0x574 */
} PLAYER;

typedef struct GlobalVars {
    char pad_00[0x3C];
    int language;                           /* 0x3C */
} GlobalVars;

/* The widget numbers of the screen. */
typedef struct InventoryWidgets {
    char pad_00[8];
    unsigned int background;                /* 0x08 */
    unsigned int titleBar;                  /* 0x0C */
    unsigned int frame;                     /* 0x10 */
    unsigned int grid;                      /* 0x14 */
    unsigned int gridItem;                  /* 0x18 */
    unsigned int gridSelected;              /* 0x1C */
    unsigned int quickPanel;                /* 0x20 */
    unsigned int quickSlot;                 /* 0x24 */
    unsigned int quickFrame;                /* 0x28 */
    unsigned int detailPanel;               /* 0x2C */
    unsigned int textPanel;                 /* 0x30 */
    unsigned int title;                     /* 0x34 */
    char pad_38[4];
    unsigned int helpRight;                 /* 0x3C */
    unsigned int helpLeft;                  /* 0x40 */
    char pad_44[4];
    unsigned int itemName;                  /* 0x48 */
    unsigned int itemAmmo;                  /* 0x4C */
    unsigned int xpBar;                     /* 0x50 */
    unsigned int xpText;                    /* 0x54 */
    char pad_58[4];
    unsigned int gridIcon;                  /* 0x5C */
    unsigned int quickIcon;                 /* 0x60 */
    unsigned int quickAmmo;                 /* 0x64 */
    unsigned int gridXP;                    /* 0x68 */
    unsigned int quickLabelTop;             /* 0x6C */
    unsigned int quickLabelBottom;          /* 0x70 */
} InventoryWidgets;

struct InventoryState {
    int mode;                               /* 0x00 */
    char pad_04[4];
    int cursorColumn;                       /* 0x08 */
    int cursorRow;                          /* 0x0C */
    int selectedColumn;                     /* 0x10 */
    int selectedRow;                        /* 0x14 */
    unsigned int item;                      /* 0x18 */
    char pad_1C[4];
    tFontPrintWindowData window;            /* 0x20 */
    unsigned char plainText;                /* 0x74 */
    char pad_75[3];
    InventoryWidgets *widgets;              /* 0x78 */
    unsigned int *items;                    /* 0x7C */
    char pad_80[0x58];
    unsigned int quickCursor;               /* 0xD8 */
    unsigned int quickItems[8];             /* 0xDC */
    void *selectedCycle;                    /* 0xFC */
    void *cursorCycle;                      /* 0x100 */
};

extern struct InventoryState D_L01_003AA0B8;
extern PLAYER *g_pActivePlayer;
extern GlobalVars *pGV;
extern char D_L01_0029FB70[];
extern char D_L01_002A0228[];

extern void HUD_DrawWidget3d__FUiUciifffUif(unsigned int widget, unsigned char mode, int x, int y, float scaleX, float scaleY, float angle, unsigned int color, float time);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern char *GetStr__Fi(int id);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintCenterScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintLeftScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY);
extern void *memset(void *dst, int value, unsigned int size);
extern int sprintf(char *out, const char *format, ...);
extern char *strcat(char *, const char *);
extern void HUD_MergeBB__FP17HUD_BoundingBox16UiUiff(HUD_BoundingBox16 *box, unsigned int first, unsigned int second, float firstTime, float secondTime);
extern int HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf(const unsigned int *ids, HUD_BoundingBox16 *box, float *out);
extern float HUD_FitScale__FPcUiPf(char *text, unsigned int width, float *out);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern ItemDef *GADGET_GetDataDef__FUi(unsigned int gadget);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
struct GadgetInfo;
extern struct GadgetInfo *GADGET_IsWeapon__FUi(unsigned int gadget);
extern float GADGET_GetParametricXPToNextLevel__FUi(unsigned int gadget);
extern unsigned int GADGET_GetModId__FUiUi(unsigned int gadget, unsigned int slot);
extern int GADGET_CanInstallMod__FUiUi(unsigned int gadget, unsigned int mod);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern ItemDef *GADGET_GetModDef__FUi(unsigned int mod);
extern void WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi(PLAYER *player, char *out, unsigned int gadget, unsigned int level, int full, unsigned int size);
extern void LOCDBASE_StringToNMixedCase__FPcUi(char *text, unsigned int size);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short x, short y, short width, short height, unsigned int color);
extern void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(tFontPrintWindowData *window);
extern void HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(tFontPrintWindowData *window, float scaleX, float scaleY);
extern int HUD_SetWidgetVisibility__FUib(unsigned int widget, int visible);
extern void HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(unsigned int icon, HUD_BoundingBox16 *box, unsigned int color);
extern void HUD_SetUseEncodedTextColorTo__Fb(int use);
extern int HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(void *fx);
extern void HUD_SetColorTargetColor__FUi(unsigned int color);
extern void SCRNINVENTORY_RenderRectWeaponXP__FUifUiUiff(unsigned int widget, float fraction, unsigned int color, unsigned int backColor, float scaleX, float scaleY);
extern void SCRNINVENTORY_RenderMoby__Fv(void);
extern void SCRNINVENTORY_ReleaseItemGeoInst__Fv(void);

static __inline__ void DrawWidget(unsigned int widget, unsigned char mode)
{
    HUD_DrawWidget3d__FUiUciifffUif(widget, mode, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

/* Packs four colour components into one word. */
static __inline__ unsigned int PackColor(unsigned int a, unsigned int b, unsigned int g, unsigned int r)
{
    unsigned int color = a << 24;

    color |= b << 16;
    color |= g << 8;
    color |= r;
    return color;
}

void SCRNINVENTORY_Render__Fv(void)
{
    HUD_BoundingBox16 box;
    int row;
    int column;

    if (D_L01_003AA0B8.mode == 0) {
        return;
    }

    DrawWidget(D_L01_003AA0B8.widgets->background, 0);
    DrawWidget(D_L01_003AA0B8.widgets->frame, 0);
    if (g_pActivePlayer->gadgets->field_44 == 0) {
        DrawWidget(0x39C, 0);
    }
    DrawWidget(D_L01_003AA0B8.widgets->grid, 0);
    DrawWidget(D_L01_003AA0B8.widgets->titleBar, 0);

    HUD_FontSetColor__FUi(0xFFFFFFFF);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_L01_003AA0B8.widgets->title, &box, 0.0f);
    HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom, GetStr__Fi(0x6C1));

    switch (D_L01_003AA0B8.mode) {
    case 1: {
        HUD_FontSetColor__FUi(0xFFFFFFFF);
        {
            unsigned int help[] = { 0x6C5, 0x6C6, 0x6C7, 0x6C9, 0 };
            GadgetData *data;
            ItemDef *def;

            HUD_MergeBB__FP17HUD_BoundingBox16UiUiff(&box, D_L01_003AA0B8.widgets->helpLeft, D_L01_003AA0B8.widgets->helpRight, 0.0f, 0.0f);
            HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf(help, &box, 0);

            if (g_pActivePlayer->gadgets->field_44 == 0) {
                char hint[0x20];
                float hintScale;

                memset(hint, 0, sizeof(hint));
                sprintf(hint, "%s/%s - %s", GetStr__Fi(0x78E), GetStr__Fi(0x78F), GetStr__Fi(0x6D4));
                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x181, &box, 0.0f);
                hintScale = HUD_FitScale__FPcUiPf(hint, GetWidth__17HUD_BoundingBox16(&box), 0);
                HUD_FontPrintCenterScaled__FssPCcff(GetCenterX__17HUD_BoundingBox16(&box), box.bottom, hint, hintScale, hintScale);
            }

            if (D_L01_003AA0B8.widgets->detailPanel != 0xFFFFFFFF) {
                DrawWidget(D_L01_003AA0B8.widgets->detailPanel, 0);
            }

            data = GADGET_GetData__FUi(D_L01_003AA0B8.item);
            def = GADGET_GetDataDef__FUi(D_L01_003AA0B8.item);
            if (GADGET_PlayerHasGadget__FUi(D_L01_003AA0B8.item) && data != 0 && def != 0) {
                char text[0x100];
                tFontPrintWindowData window;
                float scale;
                unsigned int i;

                if (pGV->language == 9 || pGV->language == 11) {
                    scale = 0.7f;
                } else if (pGV->language == 2) {
                    scale = 0.83f;
                } else if (pGV->language != 0) {
                    scale = 0.85f;
                } else {
                    scale = 0.9f;
                }

                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_L01_003AA0B8.widgets->itemName, &box, 0.0f);
                WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi(g_pActivePlayer, text, D_L01_003AA0B8.item, data->level, 0, sizeof(text));
                window.field_49 = 1;
                HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&window,
                    GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box),
                    GetWidth__17HUD_BoundingBox16(&box), GetHeight__17HUD_BoundingBox16(&box) + 5, 0);
                if (pGV->language == 2) {
                    window.marginX = 2;
                }
                window.text = text;
                window.flags = 0x8F;
                LOCDBASE_StringToNMixedCase__FPcUi(text, 0x40);
                HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(&window, scale, scale);

                if (def->maxAmmo != 0) {
                    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_L01_003AA0B8.widgets->itemAmmo, &box, 0.0f);
                    sprintf(text, "%s %d/%d", GetStr__Fi(0x6CE), data->ammo, def->maxAmmo);
                    HUD_FontPrintLeft__FssPCc(box.left, box.bottom, text);
                }

                if (GADGET_IsWeapon__FUi(D_L01_003AA0B8.item) && D_L01_003AA0B8.item != 0x11 && def->maxXP != 0) {
                    SCRNINVENTORY_RenderRectWeaponXP__FUifUiUiff(D_L01_003AA0B8.widgets->xpBar,
                        GADGET_GetParametricXPToNextLevel__FUi(D_L01_003AA0B8.item), 0xFF802020, 0xFFFDF24D, 1.0f, 1.0f);
                    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_L01_003AA0B8.widgets->xpText, &box, 0.0f);
                    sprintf(text, "%s %d/%d", GetStr__Fi(0x6CF), data->xp, def->maxXP);
                    LOCDBASE_StringToNMixedCase__FPcUi(text, 0x40);
                    HUD_FontPrintLeftScaled__FssPCcff(box.left, box.bottom, text, 0.8f, 0.8f);
                }

                for (i = 0; i < 3; i++) {
                    unsigned int mod = GADGET_GetModId__FUiUi(D_L01_003AA0B8.item, i);
                    unsigned int color;
                    unsigned int widget;

                    if (GADGET_CanInstallMod__FUiUi(D_L01_003AA0B8.item, mod)) {
                        if (GADGET_IsModInstalled__FUiUi(D_L01_003AA0B8.item, mod)) {
                            color = GADGET_GetModDef__FUi(mod)->color;
                        } else {
                            color = GADGET_GetModDef__FUi(mod)->color & 0x55FFFFFF;
                        }
                        widget = i + 0x11A;
                        HUD_SetWidgetVisibility__FUib(widget, 1);
                        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(widget, &box, 0.0f);
                        HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(i + 0x32, &box,
                            PackColor(color >> 24, (color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF));
                    } else {
                        break;
                    }
                }
            }
            SCRNINVENTORY_RenderMoby__Fv();
        }
        break;
    }

    case 2: {
        SCRNINVENTORY_ReleaseItemGeoInst__Fv();
        {
            unsigned int help[] = { 0x6D2, 0x6C6, 0x6C9, 0 };

            HUD_MergeBB__FP17HUD_BoundingBox16UiUiff(&box, D_L01_003AA0B8.widgets->helpLeft, D_L01_003AA0B8.widgets->helpRight, 0.0f, 0.0f);
            HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf(help, &box, 0);
            GADGET_GetDataDef__FUi(D_L01_003AA0B8.item);
            DrawWidget(D_L01_003AA0B8.widgets->textPanel, 0);
            if (D_L01_003AA0B8.window.text != 0) {
                if (D_L01_003AA0B8.plainText) {
                    HUD_SetUseEncodedTextColorTo__Fb(0);
                    HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&D_L01_003AA0B8.window);
                    HUD_SetUseEncodedTextColorTo__Fb(1);
                } else {
                    HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&D_L01_003AA0B8.window);
                }
            }
        }
        break;
    }

    case 3: {
        SCRNINVENTORY_ReleaseItemGeoInst__Fv();
        {
            unsigned int help[] = { 0x6C5, 0x6C4, 0x6C7, 0x6C9, 0 };
            unsigned int i;

            HUD_MergeBB__FP17HUD_BoundingBox16UiUiff(&box, D_L01_003AA0B8.widgets->helpLeft, D_L01_003AA0B8.widgets->helpRight, 0.0f, 0.0f);
            HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf(help, &box, 0);
            DrawWidget(D_L01_003AA0B8.widgets->quickPanel, 0);
            DrawWidget(D_L01_003AA0B8.widgets->quickFrame, 0);
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_L01_003AA0B8.widgets->quickLabelTop, &box, 0.0f);
            HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom - 2, GetStr__Fi(0x78E));
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_L01_003AA0B8.widgets->quickLabelBottom, &box, 0.0f);
            HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom - 2, GetStr__Fi(0x78F));

            for (i = 0; i < 8; i++) {
                unsigned int gadget = D_L01_003AA0B8.quickItems[i];

                if (D_L01_003AA0B8.quickCursor == i) {
                    if (GADGET_IsWeapon__FUi(gadget)) {
                        char ammo[0x10];
                        char maxAmmo[0x10];
                        GadgetData *data;

                        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_L01_003AA0B8.widgets->quickAmmo, &box, 0.0f);
                        data = GADGET_GetData__FUi(gadget);
                        sprintf(ammo, D_L01_0029FB70, data->ammo);
                        strcat(ammo, D_L01_002A0228);
                        sprintf(maxAmmo, D_L01_0029FB70, data->levelDefs[data->level]->maxAmmo);
                        strcat(ammo, maxAmmo);
                        HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box), ammo);
                    }
                    HUD_SetColorTargetColor__FUi(HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(D_L01_003AA0B8.cursorCycle));
                    DrawWidget(D_L01_003AA0B8.widgets->quickSlot + i, 4);
                } else {
                    DrawWidget(D_L01_003AA0B8.widgets->quickSlot + i, 0);
                }

                if (gadget != 0) {
                    ItemDef *def = GADGET_GetDataDef__FUi(gadget);

                    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_L01_003AA0B8.widgets->quickIcon + i, &box, 0.0f);
                    HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(def->icon, &box, 0xFFFFFFFF);
                }
            }
        }
        break;
    }

    default:
        *(int *)0 = 0;      /* unknown mode: stop here */
        break;
    }

    for (row = 0; row < 3; row++) {
        for (column = 0; column < 6; column++) {
            unsigned int gadget = D_L01_003AA0B8.items[row * 6 + column];
            unsigned int widget = D_L01_003AA0B8.widgets->gridItem + row * 6 + column;
            ItemDef *def = GADGET_GetDataDef__FUi(gadget);

            HUD_SetWidgetVisibility__FUib(widget, 1);
            if (D_L01_003AA0B8.cursorColumn == column && D_L01_003AA0B8.cursorRow == row) {
                HUD_SetColorTargetColor__FUi(HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(D_L01_003AA0B8.cursorCycle));
                DrawWidget(widget, 4);
            } else {
                HUD_SetColorTargetColor__FUi(0xFFFFFFFF);
                DrawWidget(widget, 0);
            }

            if (def != 0 && GADGET_PlayerHasGadget__FUi(gadget)) {
                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_L01_003AA0B8.widgets->gridIcon + row * 6 + column, &box, 0.0f);
                HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(def->icon, &box, 0xFFFFFFFF);
            }

            if (def->maxXP != 0 && GADGET_IsWeapon__FUi(gadget) && GADGET_PlayerHasGadget__FUi(gadget)) {
                SCRNINVENTORY_RenderRectWeaponXP__FUifUiUiff(D_L01_003AA0B8.widgets->gridXP + row * 6 + column,
                    GADGET_GetParametricXPToNextLevel__FUi(gadget), 0xFF802020, 0xFFFDF24D, 1.0f, 1.0f);
            }

            if (D_L01_003AA0B8.mode == 1 && D_L01_003AA0B8.selectedColumn == column && D_L01_003AA0B8.selectedRow == row) {
                widget = D_L01_003AA0B8.widgets->gridSelected + row * 6 + column;
                HUD_SetColorTargetColor__FUi(HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(D_L01_003AA0B8.selectedCycle));
                DrawWidget(widget, 4);
            }
        }
    }
}
