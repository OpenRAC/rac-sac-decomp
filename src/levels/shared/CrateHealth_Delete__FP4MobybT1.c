/* CrateHealth_Delete__FP4MobybT1 -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells the power-up inside a health crate that its parent is gone and hands it to
 * the crate teleporter, reports the destroyed crate unless told not to, and destroys it.
 */

struct Moby;

typedef struct CrateParams {
    char pad_00[0x10];
    struct Moby *powerup;       /* 0x10 */
} CrateParams;

typedef struct Moby {
    char pad_00[0x54];
    CrateParams *params;        /* 0x54 */
} Moby;

extern char g_crateHealth[];

extern void PowerupHealth_ParentDestroyed__FP4Moby(Moby *powerup);
extern void CrateTeleporter_SetPowerUp__FP4MobyT0(Moby *crate, Moby *powerup);
extern void CrateShared_NotifyDestroyed__FP18CrateShared_TroupeP4Moby(void *troupe, Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void CrateHealth_Delete__FP4MobybT1(Moby *self, int flag, int skipNotify)
{
    CrateParams *params = self->params;

    if (params->powerup != 0) {
        PowerupHealth_ParentDestroyed__FP4Moby(params->powerup);
        CrateTeleporter_SetPowerUp__FP4MobyT0(self, params->powerup);
    }
    if (!skipNotify) {
        CrateShared_NotifyDestroyed__FP18CrateShared_TroupeP4Moby(g_crateHealth, self);
    }
    params->powerup = 0;
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
