/* SCRNGALACTICMAP_Render__Fv -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the galactic map screen for its current state: the description, the
 * visible planets, the cursor and the menu.
 */

typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} HUD_BoundingBox16;

typedef struct {
    int icon; /* 0x00 */
    unsigned int widget; /* 0x04 */
} PlanetIcon;

extern unsigned int D_L01_00262388;
extern PlanetIcon D_L01_00262328[];

extern void RenderScreenBase__Fv(void);
extern unsigned int GetNumVisiblePlanets__Fv(void);
extern void RenderMenuLayer__Fv(void);
extern void DrawPlanetCursor__Fv(void);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(
    unsigned int slot, HUD_BoundingBox16 *box, unsigned int color);
extern void HUD_DrawIcon__FUiP17HUD_BoundingBox16UiUiUiUif(unsigned int icon, HUD_BoundingBox16 *box,
    unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float time);

void SCRNGALACTICMAP_Render__Fv(void)
{
    HUD_BoundingBox16 box;
    unsigned int i;

    RenderScreenBase__Fv();
    switch (D_L01_00262388) {
    case 0:
    case 1:
        break;
    case 4:
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xD9, &box, 0.0f);
        BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(0, &box, 0xFFFFFFFF);
        for (i = 0; i < GetNumVisiblePlanets__Fv(); i++) {
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_L01_00262328[i].widget, &box, 0.0f);
            HUD_DrawIcon__FUiP17HUD_BoundingBox16UiUiUiUif(D_L01_00262328[i].icon, &box,
                0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0.0f);
        }
        RenderMenuLayer__Fv();
        break;
    case 2:
    case 3:
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xD9, &box, 0.0f);
        BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(0, &box, 0xFFFFFFFF);
        for (i = 0; i < GetNumVisiblePlanets__Fv(); i++) {
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_L01_00262328[i].widget, &box, 0.0f);
            HUD_DrawIcon__FUiP17HUD_BoundingBox16UiUiUiUif(D_L01_00262328[i].icon, &box,
                0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0.0f);
        }
        DrawPlanetCursor__Fv();
        RenderMenuLayer__Fv();
        break;
    default:
        *(int *)0 = 0;
        break;
    }
}
