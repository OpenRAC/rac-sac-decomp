/* GCS_WaveCreditsGrid_LoadWave__FP4MobyP14GCS_WaveConfig -- 688 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills in the settings of a credits wave: copies one of the two default settings,
 * gives the wave its own copy of the parts those defaults point to, picks a random
 * seed and refreshes the grid.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GCS_WavePopplerGrid_LoadWave__FP4MobyP14GCS_WaveConfig.c.
 */

typedef struct WaveFormation {
    int count;
} WaveFormation;

typedef struct WaveWeaponTuning {
    int values[7];
} WaveWeaponTuning;

typedef struct WaveWeapon {
    WaveWeaponTuning *tuning;
    int values[2];
} WaveWeapon;

typedef struct WaveBehaviour {
    int values[0x37];
} WaveBehaviour;

typedef struct WaveParts {
    WaveFormation formation;
    char pad_04[4];
    WaveWeapon weapon;              /* 0x08 */
    WaveWeaponTuning tuning;        /* 0x14 */
    WaveBehaviour behaviour;        /* 0x30 */
} WaveParts;

typedef struct GCS_WaveConfig {
    int type;
    WaveFormation *formation;       /* 0x04 */
    char pad_08[0x20];
    WaveWeapon *weapon;             /* 0x28 */
    WaveBehaviour *behaviour;       /* 0x2C */
    char pad_30[0x68];
    int seed;                       /* 0x98 */
} GCS_WaveConfig;

typedef struct CreditsGridParams {
    char pad_00[8];
    unsigned char alternate;        /* 0x08 */
} CreditsGridParams;

typedef struct Moby {
    char pad_00[0x54];
    CreditsGridParams *params;      /* 0x54 */
} Moby;

extern GCS_WaveConfig g_gcs_waveDefaults[];
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern int rand(void);
extern void GCS_WaveCreditsGrid_RefreshWave__FP4MobyP14GCS_WaveConfig(Moby *grid, GCS_WaveConfig *config);

void GCS_WaveCreditsGrid_LoadWave__FP4MobyP14GCS_WaveConfig(Moby *grid, GCS_WaveConfig *config)
{
    CreditsGridParams *params = grid->params;
    GCS_WaveConfig *defaults;
    WaveParts *parts;
    WaveWeapon *weapon;
    WaveFormation *formation;
    WaveBehaviour *behaviour;
    WaveWeaponTuning *tuning;

    parts = (WaveParts *)_Alloc__6ApeMemUi10ApeMemPooli(sizeof(WaveParts), 0, 16);
    defaults = params->alternate ? &g_gcs_waveDefaults[10] : &g_gcs_waveDefaults[9];
    *config = *defaults;

    weapon = defaults->weapon;
    formation = defaults->formation;
    behaviour = defaults->behaviour;
    tuning = weapon->tuning;

    parts->formation = *formation;
    config->formation = &parts->formation;
    parts->weapon = *weapon;
    parts->tuning = *tuning;
    parts->behaviour = *behaviour;
    parts->weapon.tuning = &parts->tuning;
    config->weapon = &parts->weapon;
    config->behaviour = &parts->behaviour;

    config->seed = rand();
    GCS_WaveCreditsGrid_RefreshWave__FP4MobyP14GCS_WaveConfig(grid, config);
}
