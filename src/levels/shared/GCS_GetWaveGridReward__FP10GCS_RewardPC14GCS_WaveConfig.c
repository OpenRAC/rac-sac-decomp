/* GCS_GetWaveGridReward__FP10GCS_RewardPC14GCS_WaveConfig -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the reward vector from the wave-grid table, scaled by the wave's
 * dimension product; clears the reward when the config is disabled or in mode 1.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0F5E18.c.
 */

typedef struct {
    int first;
    int second;
} GCS_Dimensions;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} GCS_Reward;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} GCS_Vector;

typedef struct {
    int mode;                   /* 0x00 */
    GCS_Dimensions *dimensions; /* 0x04 */
    char pad08[8];              /* 0x08 */
    int index;                  /* 0x10 */
    char pad14[0x80];           /* 0x14 */
    unsigned int flags;         /* 0x94 */
} GCS_WaveConfig;

extern int D_L24_0025AAE8[];
extern GCS_Vector D_L24_0025A958[];

int GCS_GetWaveGridReward__FP10GCS_RewardPC14GCS_WaveConfig(GCS_Reward *out, const GCS_WaveConfig *cfg)
{
    int product;

    if (cfg->flags & 1 || cfg->mode == 1) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        out->w = 0.0f;
        return 0;
    }

    {
        const GCS_Dimensions *dims = cfg->dimensions;
        const GCS_Vector *selected = &D_L24_0025A958[D_L24_0025AAE8[cfg->index]];
        float scale;

        product = dims->first * dims->second;
        scale = (float)product;
        out->x = selected->x * scale;
        out->y = selected->y * scale;
        out->z = selected->z * scale;
        out->w = selected->w * scale;
    }
    return product;
}
