/* SCRNINVENTORY_RenderRectWeaponXP__FUifUiUiff -- 472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Grows a widget rectangle by the requested factors, draws its dark backdrop and then the filled bar of the given width scale.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0B7978.c.
 */
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, int *r, float f);
extern int GetWidth__17HUD_BoundingBox16(int *r);
extern int GetHeight__17HUD_BoundingBox16(int *r);
extern int fptoui(float f);
extern void HUD_DrawRectangleSimpleArea__FssssUi(short a, short b, short c, short d, unsigned int col);
extern void HUD_DrawRectangleArea__FssssffUiUiUiUif(short x, short y, short z, short w, float a, float b, unsigned int p, unsigned int q, unsigned int p2, unsigned int q2, float c);

void SCRNINVENTORY_RenderRectWeaponXP__FUifUiUiff(unsigned int id, float sw, unsigned int p, unsigned int q, float sx, float sy)
{
    int r[4];
    int d;
    int e;

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(id, r, 0.0f);
    if (sx != 0.0f || sy != 0.0f) {
        d = fptoui((float)GetWidth__17HUD_BoundingBox16(r) * sx - (float)GetWidth__17HUD_BoundingBox16(r));
        r[0] -= d;
        r[2] += d;
        e = fptoui((float)GetHeight__17HUD_BoundingBox16(r) * sy - (float)GetHeight__17HUD_BoundingBox16(r));
        r[1] -= e;
        r[3] += e;
    }
    HUD_DrawRectangleSimpleArea__FssssUi(r[0], r[1], r[2], r[3], 0xFF000000);
    r[2] = (int)((float)r[0] + (float)GetWidth__17HUD_BoundingBox16(r) * sw);
    HUD_DrawRectangleArea__FssssffUiUiUiUif(r[0], r[1], r[2], r[3], 1.0f, 1.0f, p, q, p, q, 0.0f);
}
