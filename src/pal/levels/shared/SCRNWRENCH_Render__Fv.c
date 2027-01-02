/* SCRNWRENCH_Render__Fv -- 1084 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the wrench screen: background, titles and the five wrench slots with
 * the cursor, the equipped marker and each wrench's icon.
 */

typedef struct tHUDCYCLEFX tHUDCYCLEFX;

typedef struct HUD_BoundingBox16 {
    int left;               /* 0x00 */
    int top;                /* 0x04 */
    int right;              /* 0x08 */
    int bottom;             /* 0x0C */
} HUD_BoundingBox16;

struct WrenchScreen {
    char pad_00[0x54];
    int cursor;             /* 0x54 */
    int power;              /* 0x58 */
    char pad_5C[0xD4];
    tHUDCYCLEFX *cursorFx;  /* 0x130 */
};

struct WrenchPowerEntry {
    int unk_00;             /* 0x00 */
    int name;               /* 0x04 */
    int icon;               /* 0x08 */
    unsigned int gadget;    /* 0x0C */
};

extern struct WrenchScreen D_L01_003A9B80;
extern struct WrenchPowerEntry D_L01_002670B0[];
extern tHUDCYCLEFX PAUSEMODE_G_CursorCycleFx;

extern void HUD_DrawWidget3d__FUiUciifffUif(unsigned int widget, unsigned char mode, int x, int y, float scaleX, float scaleY, float angle, unsigned int color, float time);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern char *GetStr__Fi(int id);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintCenterScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern unsigned int HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(tHUDCYCLEFX *fx);
extern void HUD_SetColorTargetColor__FUi(unsigned int color);
extern void HUD_DrawIconSimple__FUiP17HUD_BoundingBox16Ui(unsigned int id, HUD_BoundingBox16 *box, unsigned int color);

static __inline__ void DrawWidget(unsigned int widget, unsigned char mode)
{
    HUD_DrawWidget3d__FUiUciifffUif(widget, mode, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

static __inline__ void SetCycleColor(tHUDCYCLEFX *fx)
{
    HUD_SetColorTargetColor__FUi(HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(fx));
}

void SCRNWRENCH_Render__Fv(void)
{
    HUD_BoundingBox16 box;
    unsigned int i;

    DrawWidget(0x338, 0);
    DrawWidget(0x337, 0);

    HUD_FontSetColor__FUi(0xFFFFFFFF);

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x221, &box, 0.0f);
    HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom, GetStr__Fi(0x6C2));

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x21E, &box, 0.0f);
    HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom, GetStr__Fi(0x707));

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x21F, &box, 0.0f);
    HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom, GetStr__Fi(0x6C9));

    for (i = 0; i < 5; i++) {
        if (GADGET_PlayerHasGadget__FUi(D_L01_002670B0[i].gadget) && i == D_L01_003A9B80.cursor) {
            SetCycleColor(D_L01_003A9B80.cursorFx);
            DrawWidget(i + 0x33E, 4);
            DrawWidget(0x3C6, 0);

            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x222, &box, 0.0f);
            HUD_FontPrintCenterScaled__FssPCcff(GetCenterX__17HUD_BoundingBox16(&box), box.bottom, GetStr__Fi(D_L01_002670B0[i].name), 1.0f, 1.0f);
        } else if (GADGET_PlayerHasGadget__FUi(D_L01_002670B0[i].gadget)) {
            DrawWidget(0x3C6, 0);
            DrawWidget(i + 0x33E, 0);
        } else {
            HUD_SetColorTargetColor__FUi(0x55555555);
            DrawWidget(i + 0x33E, 4);
            DrawWidget(0x3C6, 0);
        }

        if (i == D_L01_003A9B80.power) {
            SetCycleColor(&PAUSEMODE_G_CursorCycleFx);
            DrawWidget(i + 0x339, 4);
        }

        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(i + 0x218, &box, 0.0f);
        if (GADGET_PlayerHasGadget__FUi(D_L01_002670B0[i].gadget) || D_L01_002670B0[i].gadget == 1)
            HUD_DrawIconSimple__FUiP17HUD_BoundingBox16Ui(D_L01_002670B0[i].icon, &box, 0xFFFFFFFF);
        else
            HUD_DrawIconSimple__FUiP17HUD_BoundingBox16Ui(D_L01_002670B0[i].icon, &box, 0xFF505050);
    }
}
