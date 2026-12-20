/* sn_dereg_frame -- 12 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/sn_dereg_frame.c (commit 3470a58cb).
 */

extern void *sn_frame_table[];
extern void *__deregister_frame_info(void *begin);

void sn_dereg_frame(void)
{
    __deregister_frame_info(sn_frame_table);
}
