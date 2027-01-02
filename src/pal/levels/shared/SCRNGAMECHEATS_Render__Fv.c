/* SCRNGAMECHEATS_Render__Fv -- 468 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the cheats screen: title, left and right captions, the pause menu
 * and the footer text.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0CC378.c.
 */

typedef struct {
    short f0;
    char pad_02[6];
    short f8;
    char pad_0A[2];
    short fC;
    char pad_0E[2];
} BBox;

extern void HUD_DrawScreen__FUiUif(unsigned int id, unsigned int c, float f);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, BBox *box, float f);
extern int GetCenterX__17HUD_BoundingBox16(BBox *box);
extern char *GetStr__Fi(int id);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, char *s);
extern void HUD_FontPrintRight__FssPCc(short x, short y, char *s);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, char *s);
extern void HUD_SetUseEncodedTextColorTo__Fb(int b);
extern void PAUSEMENU_Render__FP10tPAUSEMENU(void *menu);
extern void HUD_FontSetColor__FUi(unsigned int c);
extern void BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(unsigned int slot, BBox *box, unsigned int c);
extern char D_L01_003A9500[];

void SCRNGAMECHEATS_Render__Fv(void)
{
    BBox box;
    short x;
    short y;

    HUD_DrawScreen__FUiUif(0x1B, 0xFFFFFFFF, 0.0f);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xAA, &box, 0.0f);
    x = GetCenterX__17HUD_BoundingBox16(&box);
    y = box.fC;
    HUD_FontPrintCenter__FssPCc(x, y, GetStr__Fi(0x768));
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xAD, &box, 0.0f);
    x = box.f8;
    y = box.fC;
    HUD_FontPrintRight__FssPCc(x, y, GetStr__Fi(0x6C9));
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xA6, &box, 0.0f);
    y = box.fC;
    x = box.f0;
    HUD_FontPrintLeft__FssPCc(x, y, GetStr__Fi(0x720));
    HUD_SetUseEncodedTextColorTo__Fb(0);
    PAUSEMENU_Render__FP10tPAUSEMENU(D_L01_003A9500);
    HUD_SetUseEncodedTextColorTo__Fb(1);
    HUD_FontSetColor__FUi(0xFFFFFFFF);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xA5, &box, 0.0f);
    x = GetCenterX__17HUD_BoundingBox16(&box);
    y = box.fC;
    HUD_FontPrintCenter__FssPCc(x, y, GetStr__Fi(0x768));
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xAB, &box, 0.0f);
    x = GetCenterX__17HUD_BoundingBox16(&box);
    y = box.fC;
    HUD_FontPrintCenter__FssPCc(x, y, GetStr__Fi(0x771));
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xAC, &box, 0.0f);
    BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(0, &box, 0xFFFFFFFF);
}
