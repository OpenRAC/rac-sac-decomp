/* dl_mspace_max_footprint -- 16 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/__default_terminate.c (commit 3470a58cb).
 */

extern void abort(void) __attribute__((noreturn));

void dl_mspace_max_footprint(void)
{
    abort();
}
