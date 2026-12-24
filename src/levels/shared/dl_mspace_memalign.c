/* dl_mspace_memalign -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes its parameters on to func_FE_0AB410 and returns its result.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/frontend/FRONTEND_0036D8.c.
 */

void *func_FE_0AB410(void *mspace, unsigned int alignment, unsigned int bytes);

void *dl_mspace_memalign(void *mspace, unsigned int alignment, unsigned int bytes)
{
    return func_FE_0AB410(mspace, alignment, bytes);
}
