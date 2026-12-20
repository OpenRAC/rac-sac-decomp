/* DRAW_DrawCard2DUntexturedImmediate__FiiUiUiUsUiUi -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws an untextured flat-shaded 2D card rectangle at the given position
 * and size with a fixed alpha, then applies the material to the returned
 * draw object when one was created.
 */

typedef struct DrawObj DrawObj;

extern DrawObj *UTIL_DrawFlatShadedRect__FiiUiUiUiUc(int x, int y, unsigned int w, unsigned int h, unsigned int color, unsigned char alpha);
extern void SetMaterial__7DrawObjUi11AgxCullMode(DrawObj *self, unsigned int material, int cull);

DrawObj *DRAW_DrawCard2DUntexturedImmediate__FiiUiUiUsUiUi(int x, int y, unsigned int w, unsigned int h, unsigned short unused, unsigned int color, unsigned int material)
{
    DrawObj *obj;

    obj = UTIL_DrawFlatShadedRect__FiiUiUiUiUc(x, y, w, h, color, 30);
    if (obj != 0) {
        SetMaterial__7DrawObjUi11AgxCullMode(obj, material, 2);
    }
    return obj;
}
