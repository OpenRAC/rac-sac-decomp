/* GENPAR_QwarkRocketRefreshConfig__FP24GENPAR_QwarkRocketConfigUi -- 376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Derives the per-random-unit ranges of the rocket particles and converts
 * the packed colour to four floats.
 */

typedef struct GENPAR_QwarkRocketConfig {
    float minLife;              /* 0x00 */
    float maxLife;              /* 0x04 */
    float minSpin;              /* 0x08 */
    float maxSpin;              /* 0x0C */
    float field_10;             /* 0x10 */
    float field_14;             /* 0x14 */
    unsigned int color;         /* 0x18 */
    float minSpeed;             /* 0x1C */
    float maxSpeed;             /* 0x20 */
    float minPitch;             /* 0x24 */
    float maxPitch;             /* 0x28 */
    char pad_2C[4];
    float lifeScale;            /* 0x30 */
    float spinScale;            /* 0x34 */
    float field_38;             /* 0x38 */
    float colorValues[4];       /* 0x3C */
    float speedScale;           /* 0x4C */
    float pitchScale;           /* 0x50 */
} GENPAR_QwarkRocketConfig;

void GENPAR_QwarkRocketRefreshConfig__FP24GENPAR_QwarkRocketConfigUi(GENPAR_QwarkRocketConfig *config, unsigned int flags)
{
    config->lifeScale = (config->maxLife - config->minLife) * 4.6566128730773926e-10f;
    config->spinScale = (config->maxSpin - config->minSpin) * 4.6566128730773926e-10f;
    config->field_38 = config->field_10 - config->field_14;
    config->colorValues[0] = (float)(config->color & 0xFF);
    config->colorValues[1] = (float)((config->color >> 8) & 0xFF);
    config->colorValues[2] = (float)((config->color >> 16) & 0xFF);
    config->colorValues[3] = (float)((config->color >> 24) & 0xFF);
    config->speedScale = (config->maxSpeed - config->minSpeed) * 4.6566128730773926e-10f;
    config->pitchScale = (config->maxPitch - config->minPitch) * 4.6566128730773926e-10f;
}
