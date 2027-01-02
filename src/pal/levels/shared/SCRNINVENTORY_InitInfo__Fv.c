/* SCRNINVENTORY_InitInfo__Fv -- 540 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Prepares the description window of the selected gadget: places it in its
 * widget and joins the gadget description with those of the installed mods.
 */

typedef struct HUD_BoundingBox16 {
    int left, top, right, bottom;
} HUD_BoundingBox16;

typedef struct tFontPrintWindowData {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int bottom;                     /* 0x0C */
    short marginX;                  /* 0x10 */
    short marginY;                  /* 0x12 */
    const char *text;               /* 0x14 */
    char pad_18[0x8];
    unsigned int flags;             /* 0x20 */
    char pad_24[0x15];
    unsigned char autoScroll;       /* 0x39 */
    char pad_3A[0x1A];
} tFontPrintWindowData;

struct InventoryState {
    char pad_00[0x18];
    unsigned int item;              /* 0x18 */
    char pad_1C[0x4];
    tFontPrintWindowData window;    /* 0x20 */
    unsigned char unk_74;           /* 0x74 */
    char pad_75[0x3];
    const unsigned int *widgets;    /* 0x78 */
};

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level;             /* 0x5C */
} GadgetData;

typedef struct GadgetDef {
    char pad_00[0x14];
    int description;                /* 0x14 */
} GadgetDef;

extern struct InventoryState D_L01_003AA0B8;
extern char D_L01_003A9CB8[];
extern const char D_L01_002A0DC8[];

extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern GadgetDef *GADGET_GetDefAtLevel__FUiUi(unsigned int gadget, unsigned int level);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short x, short y, short width, short height, unsigned int color);
extern char *GetStr__Fi(int id);
extern char *strcat(char *, const char *);
extern unsigned int GADGET_GetModId__FUiUi(unsigned int gadget, unsigned int slot);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern GadgetDef *GADGET_GetModDef__FUi(unsigned int mod);

void SCRNINVENTORY_InitInfo__Fv(void)
{
    HUD_BoundingBox16 box;
    GadgetDef *def;
    unsigned int i;

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_L01_003AA0B8.widgets[22], &box, 0.0f);
    def = GADGET_GetDefAtLevel__FUiUi(D_L01_003AA0B8.item, GADGET_GetData__FUi(D_L01_003AA0B8.item)->level);
    if (def != 0) {
        HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(
            &D_L01_003AA0B8.window,
            GetCenterX__17HUD_BoundingBox16(&box),
            GetCenterY__17HUD_BoundingBox16(&box),
            GetWidth__17HUD_BoundingBox16(&box),
            GetHeight__17HUD_BoundingBox16(&box),
            0x40602020);
        D_L01_003AA0B8.window.top += 5;
        D_L01_003AA0B8.window.bottom -= 5;
        D_L01_003AA0B8.window.marginX = 5;
        D_L01_003AA0B8.window.marginY = 5;
        D_L01_003AA0B8.window.flags |= 0x840;
        D_L01_003AA0B8.window.autoScroll = 0;
        D_L01_003AA0B8.unk_74 = def->description == 0xAB6;

        D_L01_003A9CB8[0] = 0;
        strcat(D_L01_003A9CB8, GetStr__Fi(def->description));
        strcat(D_L01_003A9CB8, D_L01_002A0DC8);
        for (i = 0; i < 3; i++) {
            unsigned int mod = GADGET_GetModId__FUiUi(D_L01_003AA0B8.item, i);

            if (GADGET_IsModInstalled__FUiUi(D_L01_003AA0B8.item, mod)) {
                GadgetDef *modDef = GADGET_GetModDef__FUi(mod);

                strcat(D_L01_003A9CB8, GetStr__Fi(0x1C3));
                strcat(D_L01_003A9CB8, GetStr__Fi(0x1C3));
                strcat(D_L01_003A9CB8, GetStr__Fi(modDef->description));
            }
        }
        D_L01_003AA0B8.window.text = D_L01_003A9CB8;
    } else {
        D_L01_003AA0B8.window.text = 0;
    }
}
