/* Confetti_RefreshConfig__FP22Confetti_EmitterConfig -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the values that follow from an emitter's settings: the scales that bring a
 * random number into each range and the inverses of the two durations.
 */

typedef struct Range {
    float min;                      /* 0x00 */
    float max;                      /* 0x04 */
} Range;

typedef struct Confetti_EmitterConfig {
    Range range_00;                 /* 0x00 */
    float field_08;                 /* 0x08 */
    Range range_0C;                 /* 0x0C */
    Range range_14;                 /* 0x14 */
    unsigned int time_1C;           /* 0x1C */
    unsigned int time_20;           /* 0x20 */
    int field_24;                   /* 0x24 */
    Range range_28;                 /* 0x28 */
    Range range_30;                 /* 0x30 */
    char pad_38[0xC];
    float scale_30;                 /* 0x44 */
    float scale_28;                 /* 0x48 */
    float scale_00;                 /* 0x4C */
    float scale_0C;                 /* 0x50 */
    float scale_14;                 /* 0x54 */
    float invTime_1C;               /* 0x58 */
    float invTime_20;               /* 0x5C */
} Confetti_EmitterConfig;

/* One step of rand() as a part of 1. */
#define RAND_STEP 4.6566129e-10f

void Confetti_RefreshConfig__FP22Confetti_EmitterConfig(Confetti_EmitterConfig *config)
{
    config->scale_30 = (config->range_30.max - config->range_30.min) * RAND_STEP;
    config->scale_28 = (config->range_28.max - config->range_28.min) * RAND_STEP;
    config->scale_00 = (config->range_00.max - config->range_00.min) * RAND_STEP;
    config->scale_0C = (config->range_0C.max - config->range_0C.min) * RAND_STEP;
    config->scale_14 = (config->range_14.max - config->range_14.min) * RAND_STEP;
    config->invTime_1C = 1.0f / (float)config->time_1C;
    config->invTime_20 = 1.0f / (float)config->time_20;
}
