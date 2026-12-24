/* GCS_RewardReset__Fv -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the rewards of the space combat game: the sums, the counts of the three kinds and,
 * unless a saved flag of the game is set, one more byte whose meaning is unknown.
 */

typedef struct GCS_RewardSums {
    float values[4];
} GCS_RewardSums;

typedef struct GCS {
    char pad_00[0x4418C];
    int rewardCounts[3];                    /* 0x4418C */
    int rewardTotal;                        /* 0x44198 */
} GCS;

extern GCS_RewardSums D_L24_003A2FE4;
extern unsigned char D_L24_002C86A9;
extern GCS g_gcs;
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);

static __inline__ void SetSums(GCS_RewardSums *sums, float value)
{
    sums->values[0] = value;
    sums->values[1] = value;
    sums->values[2] = value;
    sums->values[3] = value;
}

void GCS_RewardReset__Fv(void)
{
    int i;

    SetSums(&D_L24_003A2FE4, 0.0f);
    for (i = 0; i < 3; i++) {
        g_gcs.rewardCounts[i] = 0;
    }
    g_gcs.rewardTotal = 0;
    if (!GLOBAL_GetFlagBit__FUiUc(30, 2)) {
        D_L24_002C86A9 = 0;
    }
}
