/* VehicleSectionStarter_Init__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the enemies of the first formation on the first start or a restart.
 */

typedef struct MobyLink {
    struct Moby *moby;          /* 0x00 */
} MobyLink;

typedef struct StarterParams {
    MobyLink section;           /* 0x00 */
    MobyLink formation;         /* 0x04 */
    unsigned char drawAhead;    /* 0x08 */
} StarterParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x54 - 0x46];
    struct StarterParams *params;          /* 0x54 */
} Moby;

extern unsigned char g_moby_firstInit;
extern unsigned char D_L08_001F0814;    /* the starter must run again */
extern void VehicleFormation_CountNumberOfEnemies__FP4Moby(Moby *formation);

int VehicleSectionStarter_Init__FP4Moby(Moby *moby)
{
    if (g_moby_firstInit || D_L08_001F0814) {
        VehicleFormation_CountNumberOfEnemies__FP4Moby(moby->params->formation.moby);
    }
    return -1;
}
