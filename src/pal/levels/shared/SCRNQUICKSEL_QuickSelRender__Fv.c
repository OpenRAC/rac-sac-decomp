/* SCRNQUICKSEL_QuickSelRender__Fv -- 1976 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the quick select ring. The four-way ring shows a fixed name and icon for each direction.
 * The weapon ring shows the icon of each gadget and a bar for its experience, and the name and
 * ammunition of the gadget under the cursor. A ring without gadgets shows a message instead.
 * The retail code also looks up the definition of the gadget under the cursor without using it.
 * The European release keeps the changes to the window of the name in variables: once language 9
 * has been shown they stay at the values of that language. It also makes the text of the name
 * smaller, most of all in language 9.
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
    int field_24;                           /* 0x24 */
    int field_28;                           /* 0x28 */
    char pad_2C[0x28];
} tFontPrintWindowData;

/* Widget ids of the ring that is shown. */
typedef struct QuickSelectLayout {
    unsigned int background;                /* 0x00 */
    unsigned int frame;                     /* 0x04 */
    unsigned int slots;                     /* 0x08 */
    unsigned int icons;                     /* 0x0C */
    unsigned int bars;                      /* 0x10 */
    int field_14;                           /* 0x14 */
    unsigned int name;                      /* 0x18 */
    unsigned int ammo;                      /* 0x1C */
} QuickSelectLayout;

typedef struct QuickSelectStruc {
    int field_00;                           /* 0x00 */
    int field_04;                           /* 0x04 */
    unsigned int previousWeapon;            /* 0x08 */
    int phase;                              /* 0x0C */
    int slot;                               /* 0x10 */
    QuickSelectLayout *layout;              /* 0x14 */
    unsigned int *gadgets;                  /* 0x18 */
    int field_1C;                           /* 0x1C */
    int lastButtons;                        /* 0x20 */
    struct tHUDCYCLEFX *cycle;              /* 0x24 */
    int refresh;                            /* 0x28 */
    int mode;                               /* 0x2C */
} QuickSelectStruc;

typedef struct GadgetLevel {
    char pad_00[0x40];
    int maxAmmo;                            /* 0x40 */
} GadgetLevel;

typedef struct GadgetData {
    char pad_00[0x10];
    GadgetLevel *levels[19];                /* 0x10 */
    int level;                              /* 0x5C */
    int ammo;                               /* 0x60 */
    unsigned int experience;                /* 0x64 */
} GadgetData;

typedef struct GadgetDef {
    char pad_00[0x2C];
    unsigned int icon;                      /* 0x2C */
    int field_30;                           /* 0x30 */
    unsigned int maxExperience;             /* 0x34 */
} GadgetDef;

typedef struct GlobalVars {
    char pad_00[0x3C];
    int language;                           /* 0x3C */
} GlobalVars;

typedef struct PLAYER PLAYER;
extern GlobalVars *pGV;
extern QuickSelectStruc D_L01_003A9228;
extern unsigned int D_L01_00263710[4];
extern int D_L01_00263720[4];
/* Changes to the window of the gadget's name: up, taller, to the left, wider; and the text scale of language 9. */
extern int D_PAL_L01_00264118;
extern int D_PAL_L01_0026411C;
extern int D_PAL_L01_00264120;
extern int D_PAL_L01_00264124;
extern float D_PAL_L01_00264128;
extern const char D_L01_0029FB70[];
extern const char D_L01_002A0228[];
extern PLAYER *g_pActivePlayer;
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern unsigned int HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(struct tHUDCYCLEFX *cycle);
extern void HUD_SetColorTargetColor__FUi(unsigned int color);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern char *GetStr__Fi(int id);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short x, short y, short width, short height, unsigned int color);
extern void HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(tFontPrintWindowData *window, float scaleX, float scaleY);
extern void HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(unsigned int icon, HUD_BoundingBox16 *box, unsigned int color);
extern void HUD_DrawWidget3d__FUiUciifffUif(unsigned int widget, unsigned char mode, int x, int y, float scaleX, float scaleY, float angle, unsigned int color, float time);
extern void HUD_DrawRectangle__FUiffUiUiUiUif(unsigned int widget, float scaleX, float scaleY, unsigned int colorA, unsigned int colorB, unsigned int colorC, unsigned int colorD, float time);
extern void HUD_DrawRectangleArea__FssssffUiUiUiUif(short left, short top, short right, short bottom, float scaleX, float scaleY, unsigned int colorA, unsigned int colorB, unsigned int colorC, unsigned int colorD, float time);
extern GadgetDef *GADGET_GetDataDef__FUi(unsigned int gadget);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern struct GadgetInfo *GADGET_IsWeapon__FUi(unsigned int gadget);
extern int GADGET_GetCurrentPowerLevel__FUi(unsigned int gadget);
extern void WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi(PLAYER *player, char *out, unsigned int gadget, unsigned int level, int full, unsigned int size);
extern int sprintf(char *out, const char *format, ...);
extern char *strcat(char *out, const char *text);

static __inline__ void DrawWidgetScaled(unsigned int widget, unsigned char mode, float scale)
{
    HUD_DrawWidget3d__FUiUciifffUif(widget, mode, 0, 0, scale, scale, 0.0f, 0xFFFFFFFF, 0.0f);
}

static __inline__ void DrawWidget(unsigned int widget, unsigned char mode)
{
    HUD_DrawWidget3d__FUiUciifffUif(widget, mode, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

static __inline__ void GetCurrentWeaponName(PLAYER *player, char *out, unsigned int gadget, unsigned int size)
{
    WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi(player, out, gadget, GADGET_GetCurrentPowerLevel__FUi(gadget), 0, size);
}

void SCRNQUICKSEL_QuickSelRender__Fv(void)
{
    HUD_BoundingBox16 box;
    unsigned int count;
    unsigned int direction;
    unsigned int i;
    float scale = 1.0f;

    if (D_L01_003A9228.mode != 4 && D_L01_003A9228.gadgets == 0) {
        return;
    }
    count = 0;
    if (D_L01_003A9228.phase == 1) {
        DrawWidget(D_L01_003A9228.layout->background, 0);
        DrawWidget(D_L01_003A9228.layout->frame, 0);
        if (D_L01_003A9228.mode == 4) {
            for (direction = 0; direction < 4; direction++) {
                unsigned int slot = direction * 2;

                if (D_L01_003A9228.slot == slot) {
                    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_L01_003A9228.layout->name, &box, 0.0f);
                    HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box), GetStr__Fi(D_L01_00263720[direction]));
                    HUD_SetColorTargetColor__FUi(HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(D_L01_003A9228.cycle));
                    DrawWidget(D_L01_003A9228.layout->slots + slot, 4);
                } else {
                    DrawWidget(D_L01_003A9228.layout->slots + slot, 0);
                }
                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_L01_003A9228.layout->icons + slot, &box, 0.0f);
                HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(D_L01_00263710[direction], &box, 0xFFFFFFFF);
            }
        } else {
            for (i = 0; i < 8; i++) {
                unsigned int gadget = D_L01_003A9228.gadgets[i];

                if (D_L01_003A9228.slot == i) {
                    HUD_SetColorTargetColor__FUi(HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(D_L01_003A9228.cycle));
                    DrawWidgetScaled(D_L01_003A9228.layout->slots + i, 4, scale);
                    if (gadget != 0) {
                        char name[128];
                        tFontPrintWindowData window;
                        GadgetData *data;

                        GADGET_GetDataDef__FUi(gadget);
                        data = GADGET_GetData__FUi(gadget);
                        HUD_FontSetColor__FUi(0xFFFFFFFF);
                        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_L01_003A9228.layout->name, &box, 0.0f);
                        GetCurrentWeaponName(g_pActivePlayer, name, gadget, sizeof(name));
                        if (pGV->language == 9) {
                            D_PAL_L01_00264118 = 5;
                            D_PAL_L01_0026411C = 10;
                            D_PAL_L01_00264120 = 0;
                            D_PAL_L01_00264124 = 0;
                        }
                        HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&window,
                            GetCenterX__17HUD_BoundingBox16(&box) - D_PAL_L01_00264120, GetCenterY__17HUD_BoundingBox16(&box) - D_PAL_L01_00264118,
                            GetWidth__17HUD_BoundingBox16(&box) + D_PAL_L01_00264124, GetHeight__17HUD_BoundingBox16(&box) + D_PAL_L01_0026411C, 0x40602020);
                        window.text = name;
                        window.flags = 0x8F;
                        window.field_28 = 0;
                        if (pGV->language == 9) {
                            HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(&window, D_PAL_L01_00264128, D_PAL_L01_00264128);
                        } else {
                            HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(&window, 0.9f, 0.9f);
                        }
                        if (GADGET_IsWeapon__FUi(gadget)) {
                            char ammo[16];
                            char maxAmmo[16];

                            sprintf(ammo, D_L01_0029FB70, data->ammo);
                            strcat(ammo, D_L01_002A0228);
                            sprintf(maxAmmo, D_L01_0029FB70, data->levels[data->level]->maxAmmo);
                            strcat(ammo, maxAmmo);
                            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_L01_003A9228.layout->ammo, &box, 0.0f);
                            HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box), ammo);
                        }
                    }
                } else {
                    DrawWidgetScaled(D_L01_003A9228.layout->slots + i, 0, scale);
                }
                if (gadget != 0) {
                    GadgetDef *def = GADGET_GetDataDef__FUi(gadget);
                    GadgetData *data = GADGET_GetData__FUi(gadget);

                    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_L01_003A9228.layout->icons + i, &box, 0.0f);
                    HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(def->icon, &box, 0xFFFFFFFF);
                    if (def->maxExperience != 0) {
                        float experience = data->experience;
                        float maximum = def->maxExperience;
                        float width;

                        width = 1.0f - experience / maximum;

                        HUD_DrawRectangle__FUiffUiUiUiUif(D_L01_003A9228.layout->bars + i, scale, scale, 0xFF802020, 0xFFFDF24D, 0xFF802020, 0xFFFDF24D, 0.0f);
                        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_L01_003A9228.layout->bars + i, &box, 0.0f);
                        width *= GetWidth__17HUD_BoundingBox16(&box);
                        HUD_DrawRectangleArea__FssssffUiUiUiUif(box.right - (int)width, box.top, box.right, box.bottom,
                            scale, scale, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0.0f);
                    }
                    count++;
                }
            }
            if (count == 0) {
                tFontPrintWindowData window;

                HUD_FontSetColor__FUi(0xFFFFFFFF);
                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_L01_003A9228.layout->name, &box, 0.0f);
                HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&window,
                    GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box),
                    GetWidth__17HUD_BoundingBox16(&box), GetHeight__17HUD_BoundingBox16(&box), 0);
                window.text = GetStr__Fi(0xA62);
                window.flags = 0x83;
                HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(&window, 0.9f, 0.9f);
            }
        }
    }
}
