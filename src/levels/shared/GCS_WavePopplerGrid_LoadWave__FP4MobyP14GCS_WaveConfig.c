/* GCS_WavePopplerGrid_LoadWave__FP4MobyP14GCS_WaveConfig -- 664 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills in the settings of a poppler wave: copies the default settings, gives the
 * wave its own copy of the parts those defaults point to, picks a random seed and
 * refreshes the grid.
 */

typedef struct WaveFormation {
    int columns;
    int rows;
} WaveFormation;

typedef struct WaveWeaponTuning {
    int values[7];
} WaveWeaponTuning;

typedef struct WaveWeapon {
    WaveWeaponTuning *tuning;
    int values[2];
} WaveWeapon;

typedef struct WaveBehaviour {
    int values[0x57];
} WaveBehaviour;

typedef struct WaveParts {
    WaveFormation formation;
    char pad_08[8];
    WaveWeapon weapon;
    WaveWeaponTuning tuning;
    WaveBehaviour behaviour;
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

typedef struct Moby Moby;
extern GCS_WaveConfig D_L24_00259870;
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern int rand(void);
extern void GCS_WavePopplerGrid_RefreshWave__FP4MobyP14GCS_WaveConfig(Moby *grid, GCS_WaveConfig *config);

void GCS_WavePopplerGrid_LoadWave__FP4MobyP14GCS_WaveConfig(Moby *grid, GCS_WaveConfig *config)
{
    GCS_WaveConfig *defaults;
    WaveParts *parts;
    WaveWeapon *weapon;
    WaveFormation *formation;
    WaveBehaviour *behaviour;
    WaveWeaponTuning *tuning;

    parts = (WaveParts *)_Alloc__6ApeMemUi10ApeMemPooli(sizeof(WaveParts), 0, 16);
    defaults = &D_L24_00259870;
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
    GCS_WavePopplerGrid_RefreshWave__FP4MobyP14GCS_WaveConfig(grid, config);
}
