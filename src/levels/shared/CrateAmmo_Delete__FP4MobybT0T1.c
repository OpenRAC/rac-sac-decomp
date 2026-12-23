/* CrateAmmo_Delete__FP4MobybT0T1 -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes an ammo crate, telling its troupe unless told not to, and hands its
 * power-up to the teleporter.
 */

struct Moby;

extern char g_crateAmmo[];
extern void CrateShared_NotifyDestroyed__FP18CrateShared_TroupeP4Moby(void *troupe,
    struct Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int arg1, int arg2, int arg3);
extern void CrateTeleporter_SetPowerUp__FP4MobyT0(struct Moby *moby, struct Moby *powerUp);

void CrateAmmo_Delete__FP4MobybT0T1(struct Moby *moby, int arg1, struct Moby *powerUp, int silent)
{
    if (!silent) {
        CrateShared_NotifyDestroyed__FP18CrateShared_TroupeP4Moby(g_crateAmmo, moby);
    }
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    CrateTeleporter_SetPowerUp__FP4MobyT0(moby, powerUp);
}
