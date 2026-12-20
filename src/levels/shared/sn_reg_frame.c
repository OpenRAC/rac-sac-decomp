/* sn_reg_frame -- 20 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/sn_reg_frame.c (commit 3470a58cb).
 */

struct object;
extern void *sn_frame_table[];
extern struct object D_FE_002564C0;
extern void __register_frame_info_table(void *begin, struct object *record);

void sn_reg_frame(void)
{
    __register_frame_info_table(sn_frame_table, &D_FE_002564C0);
}
