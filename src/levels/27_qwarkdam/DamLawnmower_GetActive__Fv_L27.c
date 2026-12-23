/* DamLawnmower_GetActive__Fv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the active lawnmower, or null when none is active.
 */

struct Moby;

extern struct Moby *D_L27_0020B744;

extern int DamLawnmower_IsActive__Fv(void);

struct Moby *DamLawnmower_GetActive__Fv(void)
{
    return DamLawnmower_IsActive__Fv() ? D_L27_0020B744 : 0;
}
