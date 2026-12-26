/* RIBBON_MoveEndpoint__FP24RIBBON_Linear2DFlatGroupPC20RIBBON_Linear2DPointfb -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the end of a flat 2D ribbon to a point.
 */

struct RIBBON_Linear2DFlatGroup;
struct RIBBON_Linear2DPoint;

extern void RIBBON_MoveEndpointTemplate__H1Z24RIBBON_Linear2DFlatGroup_PX01PCQ2X019PointTypefb_v(struct RIBBON_Linear2DFlatGroup *group,
    const struct RIBBON_Linear2DPoint *point, float value, int flag);

void RIBBON_MoveEndpoint__FP24RIBBON_Linear2DFlatGroupPC20RIBBON_Linear2DPointfb(struct RIBBON_Linear2DFlatGroup *group,
    const struct RIBBON_Linear2DPoint *point, float value, int flag)
{
    RIBBON_MoveEndpointTemplate__H1Z24RIBBON_Linear2DFlatGroup_PX01PCQ2X019PointTypefb_v(group, point, value, flag);
}
