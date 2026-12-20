/* GCSASTEROID_GetRewardSum__FP10GCS_Reward -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scales the four-float reward weight for the asteroid reward by the
 * current game-state level, stores the result in the caller's vector and
 * returns that level.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0FA730.c.
 */

typedef struct {
    char pad[0x440A8];
    int level;
} GcsState;

extern GcsState g_gcs;
extern float *GCS_GetRewardWeight__F12GCS_RewardID(int id);

int GCSASTEROID_GetRewardSum__FP10GCS_Reward(float *out)
{
    int level = g_gcs.level;
    float *v = GCS_GetRewardWeight__F12GCS_RewardID(11);
    float scale = (float)level;

    out[0] = v[0] * scale;
    out[1] = v[1] * scale;
    out[2] = v[2] * scale;
    out[3] = v[3] * scale;
    return level;
}
