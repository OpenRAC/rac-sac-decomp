/* HUDMEMCARD_Render__Fv -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the memory card overlay icons when the overlay flag is set: two
 * icons sized from their bounding boxes, then an outlined frame around the
 * second one, all tinted by the flag's low byte.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0DADB8.c.
 */

typedef struct {
    int w00;
    int w04;
    int w08;
    int w0C;
} HUD_BoundingBox;

extern unsigned int D_FE_000FC800;
extern int D_FE_000FC810[2];
extern float D_FE_000FC80C;

extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(int id, HUD_BoundingBox *box, float f);
extern void HUD_DrawIconSimple__FUiP17HUD_BoundingBox16Ui(int id, HUD_BoundingBox *box, unsigned int c);
extern void HUD_DrawIcon__FUiP17HUD_BoundingBox16UiUiUiUif(int id, HUD_BoundingBox *box, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float f);

void HUDMEMCARD_Render__Fv(void)
{
    HUD_BoundingBox box;
    unsigned int c;

    if (D_FE_000FC800 != 0) {
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_FE_000FC810[0], &box, 0.0f);
        HUD_DrawIconSimple__FUiP17HUD_BoundingBox16Ui(0x2B, &box,
            ((unsigned int)*(unsigned char *)&D_FE_000FC800 << 24) | 0xFFFFFF);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_FE_000FC810[1], &box, 0.0f);
        box.w04--;
        box.w00--;
        box.w08++;
        box.w0C++;
        c = ((unsigned int)*(unsigned char *)&D_FE_000FC800 << 24) | 0xFFFFFF;
        HUD_DrawIcon__FUiP17HUD_BoundingBox16UiUiUiUif(0x2C, &box, c, c, c, c, D_FE_000FC80C);
    }
}
