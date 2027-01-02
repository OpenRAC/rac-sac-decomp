/* SCRNCINEMATICS_Render__Fv -- 364 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the cinematic screen text: three HUD text lines placed from bounding boxes,
 * then the pause menu render and the highlighted item's background slot.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0CEBF0.c.
 */
struct HudBox {
    short h0;                /* 0x00 */
    short pad02[3];          /* 0x02 */
    unsigned short h8;       /* 0x08 */
    unsigned short pad0A;    /* 0x0A */
    unsigned short hC;       /* 0x0C */
    unsigned short pad0E;    /* 0x0E */
};

struct PauseItemRef {
    char pad0[0xD4];
    int idx;                 /* 0xD4 */
};

struct PosEntry {
    int w0;
    int w4;
    int w8;
    int wC;
};

extern char D_L01_003A9850[];
extern struct PosEntry D_L01_00265478[];

extern void HUD_DrawScreen__FUiUif(unsigned int id, unsigned int b, float f);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, struct HudBox *box, float f);
extern int GetCenterX__17HUD_BoundingBox16(struct HudBox *box);
extern char *GetStr__Fi(int id);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, char *str);
extern void HUD_FontPrintRight__FssPCc(short x, short y, char *str);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, char *str);
extern void HUD_SetUseEncodedTextColorTo__Fb(int on);
extern void PAUSEMENU_Render__FP10tPAUSEMENU(char *menu);
extern struct PauseItemRef *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(char *menu);
extern void BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(unsigned int slot, struct HudBox *box, unsigned int c);

void SCRNCINEMATICS_Render__Fv(void)
{
    struct HudBox box;
    struct PauseItemRef *item;
    short x;
    short y;

    HUD_DrawScreen__FUiUif(0x1C, 0xFFFFFFFF, 0.0f);

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xB2, &box, 0.0f);
    x = GetCenterX__17HUD_BoundingBox16(&box);
    y = box.hC;
    HUD_FontPrintCenter__FssPCc(x, y, GetStr__Fi(0x772));

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xB3, &box, 0.0f);
    x = box.h8;
    y = box.hC;
    HUD_FontPrintRight__FssPCc(x, y, GetStr__Fi(0x6C9));

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xAE, &box, 0.0f);
    y = box.hC;
    x = box.h0;
    HUD_FontPrintLeft__FssPCc(x, y, GetStr__Fi(0x793));

    HUD_SetUseEncodedTextColorTo__Fb(0);
    PAUSEMENU_Render__FP10tPAUSEMENU(D_L01_003A9850);
    HUD_SetUseEncodedTextColorTo__Fb(1);

    item = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(D_L01_003A9850);
    if (item != 0) {
        if ((&D_L01_00265478[item->idx])->wC != 0) {
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xB1, &box, 0.0f);
            BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(0, &box, 0xFFFFFFFF);
        }
    }
}
