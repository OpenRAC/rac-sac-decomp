/* RIBBON_MoveEndpoint__FP25RIBBON_LinearVOffsetGroupPC25RIBBON_LinearVOffsetPointfb -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the end of a vertically offset ribbon to a point.
 */

struct RIBBON_LinearVOffsetGroup;
struct RIBBON_LinearVOffsetPoint;

extern void RIBBON_MoveEndpointTemplate__H1Z25RIBBON_LinearVOffsetGroup_PX01PCQ2X019PointTypefb_v(struct RIBBON_LinearVOffsetGroup *group,
    const struct RIBBON_LinearVOffsetPoint *point, float value, int flag);

void RIBBON_MoveEndpoint__FP25RIBBON_LinearVOffsetGroupPC25RIBBON_LinearVOffsetPointfb(struct RIBBON_LinearVOffsetGroup *group,
    const struct RIBBON_LinearVOffsetPoint *point, float value, int flag)
{
    RIBBON_MoveEndpointTemplate__H1Z25RIBBON_LinearVOffsetGroup_PX01PCQ2X019PointTypefb_v(group, point, value, flag);
}
