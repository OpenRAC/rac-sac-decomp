/* CrateHealth_Init__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a health crate: looks up the health powerup type once, clears the
 * crate and tells the crate troupe that it is back.
 */

typedef struct CrateHealthParams {
    char pad_00[0x10];
    int unk_10;                 /* 0x10 */
} CrateHealthParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x54 - 0x46];
    CrateHealthParams *params;  /* 0x54 */
} Moby;

extern void *g_pPowerupHealthType;
extern char g_crateHealth[];
extern void *MOBY_GetType__FUi(unsigned int id);
extern void CrateShared_NotifyRespawned__FP18CrateShared_TroupeP4Moby(void *troupe, Moby *moby);

int CrateHealth_Init__FP4Moby(Moby *moby)
{
    CrateHealthParams *params = moby->params;

    if (g_pPowerupHealthType == 0) {
        g_pPowerupHealthType = MOBY_GetType__FUi(0x804865E2);
    }
    params->unk_10 = 0;
    moby->mode = 0;
    CrateShared_NotifyRespawned__FP18CrateShared_TroupeP4Moby(g_crateHealth, moby);
    return 1;
}
