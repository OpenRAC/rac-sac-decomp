/* SecurityLaserBeam_Stop__FP17SecurityLaserBeam -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the laser beam's particle group and both of its line groups.
 *
 * Adapted from SAC src/levels/shared/Navigate_FixLinks__FP8Navigate.c (call pattern only).
 */

struct Line_Group;

extern void PAR_DestroyGroup__FP9PAR_Group(char *record);
extern void Line_Stop__FP10Line_Group(struct Line_Group *group);

void SecurityLaserBeam_Stop__FP17SecurityLaserBeam(char *self)
{
    PAR_DestroyGroup__FP9PAR_Group(self + 0xD8);
    Line_Stop__FP10Line_Group((struct Line_Group *) self);
    Line_Stop__FP10Line_Group((struct Line_Group *) (self + 0x60));
}
