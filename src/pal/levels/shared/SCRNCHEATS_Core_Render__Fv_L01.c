/* SCRNCHEATS_Core_Render__Fv -- 248 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the cheat-screen text: fetches three HUD bounding boxes and prints
 * localised strings at their centre, left and right edges, then renders the
 * pause menu.
 *
 * Adapted from rac5-sm-decomp src/levels/frontend/FRONTEND_01B758.c.
 */

typedef struct {
    short x_00;
    char pad_02[6];
    unsigned short w_08;
    char pad_0A[2];
    unsigned short h_0C;
} HUD_Box;

extern void HUD_SetGuWidgetRenderState__Fv(void);
extern void HUD_DisableScissoring__Fv(void);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, HUD_Box *box, float f);
extern int GetCenterX__17HUD_BoundingBox16(HUD_Box *box);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *s);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, const char *s);
extern void HUD_FontPrintRight__FssPCc(short x, short y, const char *s);
extern char *GetStr__Fi(int id);
extern void PAUSEMENU_Render__FP10tPAUSEMENU(void *menu);
extern char D_L01_002A0DE0[];
extern char D_L01_003AA520[];

void SCRNCHEATS_Core_Render__Fv(void)
{
    HUD_Box box;

    short x;
    short y;

    HUD_SetGuWidgetRenderState__Fv();
    HUD_DisableScissoring__Fv();
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1AD, &box, 0.0f);
    HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.h_0C, D_L01_002A0DE0);
    PAUSEMENU_Render__FP10tPAUSEMENU(D_L01_003AA520);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x11E, &box, 0.0f);
    y = box.h_0C;
    x = box.x_00;
    HUD_FontPrintLeft__FssPCc(x, y, GetStr__Fi(0x727));
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x120, &box, 0.0f);
    x = box.w_08;
    y = box.h_0C;
    HUD_FontPrintRight__FssPCc(x, y, GetStr__Fi(0x6C9));
}
