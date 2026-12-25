/* EndUpdate__3Ape -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a frame: updates the core manager, then the Agl object.
 * The results of both updates are not used.
 */

extern int Update__10ApeCoreMgr(void);
extern int Update__3Agl(void);

int EndUpdate__3Ape(void *self)
{
    Update__10ApeCoreMgr();
    Update__3Agl();
    return 1;
}
