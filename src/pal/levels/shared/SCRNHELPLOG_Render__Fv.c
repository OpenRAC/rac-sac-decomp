/* SCRNHELPLOG_Render__Fv -- 368 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the screen help log: the HUD frame, the three captions placed from
 * their bounding boxes, and the pause menu's current help window.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0C3B60.c.
 */

typedef struct HUD_BoundingBox16 {
    short x;                    /* 0x00 */
    short p0;                   /* 0x02 */
    short p1;                   /* 0x04 */
    short p2;                   /* 0x06 */
    unsigned short u4;          /* 0x08 */
    unsigned short p3;          /* 0x0A */
    unsigned short u6;          /* 0x0C */
    unsigned short p4;          /* 0x0E */
} HUD_BoundingBox16;

typedef struct PauseEntry {
    char pad_00[0xD0];
    int idx;                    /* 0xD0 */
} PauseEntry;

typedef struct HelpWindow {
    char pad_00[0x14];
    char *help;                 /* 0x14 */
} HelpWindow;

extern void HUD_DrawScreen__FUiUif(unsigned int id, unsigned int mask, float f);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, HUD_BoundingBox16 *box, float f);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern char *GetStr__Fi(int id);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *s);
extern void HUD_FontPrintRight__FssPCc(short x, short y, const char *s);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, const char *s);
extern void HUD_SetUseEncodedTextColorTo__Fb(int on);
extern void PAUSEMENU_Render__FP10tPAUSEMENU(void *menu);
extern PauseEntry *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(void *menu);
extern char *GetHelpStr__Fi(int idx);
extern void HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(HelpWindow *w);
extern void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(HelpWindow *w);
extern unsigned char D_L01_003A6890[];
extern HelpWindow D_L01_003A6938;
extern PauseEntry *D_L01_00262930;

void SCRNHELPLOG_Render__Fv(void)
{
    HUD_BoundingBox16 box;
    PauseEntry *e;
    short x;
    short y;

    HUD_DrawScreen__FUiUif(0x22, 0xFFFFFFFF, 0.0f);

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xFB, &box, 0.0f);
    x = (short)GetCenterX__17HUD_BoundingBox16(&box);
    y = (short)box.u6;
    HUD_FontPrintCenter__FssPCc(x, y, GetStr__Fi(0x76A));

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xFC, &box, 0.0f);
    x = (short)box.u4;
    y = (short)box.u6;
    HUD_FontPrintRight__FssPCc(x, y, GetStr__Fi(0x6C9));

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xF7, &box, 0.0f);
    y = (short)box.u6;
    x = box.x;
    HUD_FontPrintLeft__FssPCc(x, y, GetStr__Fi(0x76D));

    HUD_SetUseEncodedTextColorTo__Fb(0);
    PAUSEMENU_Render__FP10tPAUSEMENU(D_L01_003A6890);
    HUD_SetUseEncodedTextColorTo__Fb(1);

    e = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(D_L01_003A6890);
    if (e != 0) {
        D_L01_003A6938.help = GetHelpStr__Fi(e->idx);
        if (D_L01_00262930 != e) {
            HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(&D_L01_003A6938);
            D_L01_00262930 = e;
        }
        HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&D_L01_003A6938);
    }
}
