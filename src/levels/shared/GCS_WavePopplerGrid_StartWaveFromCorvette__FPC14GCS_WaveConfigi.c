/* GCS_WavePopplerGrid_StartWaveFromCorvette__FPC14GCS_WaveConfigi -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_139E58.c (commit 3470a58cb).
 */

struct GCS_WaveDims {
    int width;
    int height;
    int id;
    int slot;
};

struct GCS_WaveConfig {
    int header;
    struct GCS_WaveDims *dimensions;
};

struct GCSMEGAROCK_Actor;

extern struct GCSMEGAROCK_Actor *GCSMEGAROCK_FindAnyOfWave__Fi(int id);
extern void GCSMEGAROCK_LaunchWave__FP17GCSMEGAROCK_Actor18GCSMEGAROCK_DoorIDPC14GCS_WaveConfig(struct GCSMEGAROCK_Actor *object, int slot,
                        struct GCS_WaveConfig *config);

void GCS_WavePopplerGrid_StartWaveFromCorvette__FPC14GCS_WaveConfigi(struct GCS_WaveConfig *config, int cell_index)
{
    struct GCS_WaveDims *dimensions = config->dimensions;
    struct GCSMEGAROCK_Actor *object = GCSMEGAROCK_FindAnyOfWave__Fi(dimensions->id);

    if (object != 0) {
        GCSMEGAROCK_LaunchWave__FP17GCSMEGAROCK_Actor18GCSMEGAROCK_DoorIDPC14GCS_WaveConfig(object, dimensions->slot, config);
    }
}
