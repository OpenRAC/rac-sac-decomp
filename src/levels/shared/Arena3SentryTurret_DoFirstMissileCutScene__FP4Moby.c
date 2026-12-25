/* Arena3SentryTurret_DoFirstMissileCutScene__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the cut scene of the first missile once, in level 14 only.
 */

typedef struct Moby Moby;

typedef struct TurretParams {
    char pad_00[4];
    Moby *camera;                   /* 0x04 */
} TurretParams;

struct Moby {
    char pad_00[0x54];
    TurretParams *params;           /* 0x54 */
};

extern unsigned char D_L14_00294A08;
extern int G_levelId;
extern void CutCamera_Activate__FP4Moby(Moby *camera);

void Arena3SentryTurret_DoFirstMissileCutScene__FP4Moby(Moby *self)
{
    TurretParams *params = self->params;

    if (!D_L14_00294A08 && G_levelId == 14) {
        D_L14_00294A08 = 1;
        if (params->camera != 0) {
            CutCamera_Activate__FP4Moby(params->camera);
        }
    }
}
