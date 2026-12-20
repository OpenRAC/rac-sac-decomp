/* GCS_WaveMiniGrid_StartWaveFromCorvette__FPC14GCS_WaveConfigi -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_139E58.c (commit 3470a58cb).
 */

struct GCS_WaveDimensions {
    int width;
    int height;
    int object_id;
    int slot;
};

struct GCS_WaveConfig {
    char pad_00[4];
    struct GCS_WaveDimensions *dimensions;
};

struct GCSCORVETTE_Actor;

extern struct GCSCORVETTE_Actor *GCSCORVETTE_FindAnyOfWave__Fi(int object_id);
extern void GCSCORVETTE_LaunchWave__FP17GCSCORVETTE_Actor18GCSCORVETTE_DoorIDPC14GCS_WaveConfig(struct GCSCORVETTE_Actor *object, int slot,
                        struct GCS_WaveConfig *config);

void GCS_WaveMiniGrid_StartWaveFromCorvette__FPC14GCS_WaveConfigi(struct GCS_WaveConfig *config, int cell_index)
{
    struct GCS_WaveDimensions *dimensions = config->dimensions;
    struct GCSCORVETTE_Actor *object = GCSCORVETTE_FindAnyOfWave__Fi(dimensions->object_id);

    if (object != 0) {
        GCSCORVETTE_LaunchWave__FP17GCSCORVETTE_Actor18GCSCORVETTE_DoorIDPC14GCS_WaveConfig(object, dimensions->slot, config);
    }
}
