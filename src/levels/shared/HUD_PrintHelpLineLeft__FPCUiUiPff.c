/* HUD_PrintHelpLineLeft__FPCUiUiPff -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Measures a left-aligned help line and prints it inside the resulting box.
 */

struct HUD_BoundingBox16 {
    int left;
    int top;
    int right;
    int bottom;
};

extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int v, struct HUD_BoundingBox16 *bb, float f);
extern int HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf(const unsigned int *p, struct HUD_BoundingBox16 *bb, float *out);

int HUD_PrintHelpLineLeft__FPCUiUiPff(const unsigned int *p, unsigned int v, float *out, float f)
{
    struct HUD_BoundingBox16 bb;

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(v, &bb, f);
    return HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf(p, &bb, out);
}
