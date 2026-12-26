/* SCRNMAP_RenderMapIcons__Fv -- 540 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the icons of the map that belong to the current sub node: a black shadow one pixel to the
 * right and below, then the icon in the pulsing colour of the screen. After the first icon of the
 * kind 0x1D the colour stays light yellow.
 *
 * Without effect: the scale starts with the zoom factor, which every icon replaces before it is
 * used, so the compiler removes the load. It only shows in the registers of the loop: the address
 * of the zoom factor belongs to the whole function, finds no register there, and is built again at
 * each of its two uses.
 */

typedef struct MapIcon {
    unsigned short x;               /* 0x00 */
    unsigned short y;               /* 0x02 */
    unsigned int icon;              /* 0x04 */
    int field_08;                   /* 0x08 */
    int subNode;                    /* 0x0C */
} MapIcon;

typedef struct MapLayer {
    char pad_00[0x2C];
    MapIcon **icons;                /* 0x2C */
} MapLayer;

typedef struct ScreenPoint {
    short x, y;
} ScreenPoint;

typedef struct tHUDCYCLEFX tHUDCYCLEFX;

extern unsigned int D_L01_00263074;
extern tHUDCYCLEFX D_L01_00263080;
extern MapLayer *D_L01_003A8AE8[];
extern float g_ZoomFactor;

extern int GAMEMAP_GetCurrentCalibrationSubNode__Fv(void);
extern unsigned int HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(tHUDCYCLEFX *cycle);
extern void SCRNMAP_TransformMapToView__FffPsT2(float x, float y, short *outX, short *outY);
extern void HUD_DrawIcon__FUissffUiUiUiUif(unsigned int icon, short x, short y, float scaleX, float scaleY,
    unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float angle);

/* Draws an icon in one colour. */
static __inline__ void DrawIcon(unsigned int icon, short x, short y, float scale, unsigned int color)
{
    HUD_DrawIcon__FUissffUiUiUiUif(icon, x, y, scale, scale, color, color, color, color, 0.0f);
}

void SCRNMAP_RenderMapIcons__Fv(void)
{
    int subNode = GAMEMAP_GetCurrentCalibrationSubNode__Fv();
    unsigned int color = HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(&D_L01_00263080);
    float scale = g_ZoomFactor;
    unsigned int i;
    int j;

    for (i = 0; i < D_L01_00263074; i++) {
        for (j = 0; D_L01_003A8AE8[i]->icons != 0 && D_L01_003A8AE8[i]->icons[j] != 0; j++) {
            MapIcon *icon = D_L01_003A8AE8[i]->icons[j];

            if (icon->icon == 1)
                scale = g_ZoomFactor * 0.5f;
            else
                scale = g_ZoomFactor;
            if (icon->subNode == subNode) {
                ScreenPoint pos;

                pos.x = 0;
                pos.y = 0;
                SCRNMAP_TransformMapToView__FffPsT2(icon->x, icon->y, &pos.x, &pos.y);
                DrawIcon(icon->icon, pos.x + 1, pos.y + 1, scale, 0xFF000000);
                if (icon->icon == 0x1D)
                    color = 0xE080FFFF;
                DrawIcon(icon->icon, pos.x, pos.y, scale, color);
            }
        }
    }
}
