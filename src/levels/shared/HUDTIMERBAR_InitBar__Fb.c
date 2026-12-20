/* HUDTIMERBAR_InitBar__Fb -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the timer bar length from the width of a HUD bounding box when the
 * bar is enabled, and to zero otherwise.
 */

typedef struct {
    short pad_00[4];            /* 0x0, extents not touched here */
} HUD_BoundingBox16;

extern float D_L01_0025CD08;

extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, HUD_BoundingBox16 *box, float scale);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *self);

void HUDTIMERBAR_InitBar__Fb(int enable)
{
    HUD_BoundingBox16 box;

    if (enable) {
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x48, &box, 0.0f);
        D_L01_0025CD08 = (float)GetWidth__17HUD_BoundingBox16(&box) - 4.0f;
    } else {
        D_L01_0025CD08 = 0.0f;
    }
}
