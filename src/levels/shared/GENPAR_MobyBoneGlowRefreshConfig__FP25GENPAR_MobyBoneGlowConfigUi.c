/* GENPAR_MobyBoneGlowRefreshConfig__FP25GENPAR_MobyBoneGlowConfigUi -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Derives the per-random-unit ranges of the bone glow particles and converts
 * the packed minimum colour to four floats.
 */

typedef struct GENPAR_MobyBoneGlowConfig {
    float minLife;              /* 0x00 */
    float maxLife;              /* 0x04 */
    float minSpin;              /* 0x08 */
    float maxSpin;              /* 0x0C */
    char pad_10[4];
    unsigned int minColor;      /* 0x14 */
    unsigned int maxColor;      /* 0x18 */
    float minPitch;             /* 0x1C */
    float maxPitch;             /* 0x20 */
    float lifeScale;            /* 0x24 */
    float spinScale;            /* 0x28 */
    float color[4];             /* 0x2C */
    float pitchScale;           /* 0x3C */
} GENPAR_MobyBoneGlowConfig;

void GENPAR_MobyBoneGlowRefreshConfig__FP25GENPAR_MobyBoneGlowConfigUi(GENPAR_MobyBoneGlowConfig *config, unsigned int flags)
{
    config->lifeScale = (config->maxLife - config->minLife) * 4.6566128730773926e-10f;
    config->spinScale = (config->maxSpin - config->minSpin) * 4.6566128730773926e-10f;
    config->color[0] = (float)(config->minColor & 0xFF);
    config->color[1] = (float)((config->minColor >> 8) & 0xFF);
    config->color[2] = (float)((config->minColor >> 16) & 0xFF);
    config->color[3] = (float)((config->minColor >> 24) & 0xFF);
    config->pitchScale = (config->maxPitch - config->minPitch) * 4.6566128730773926e-10f;
}
