/* GENPAR_UVColorRotRefreshConfig__FP23GENPAR_UVColorRotConfigUi -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the reciprocal of the duration, converts the packed bytes of the
 * config colour to floats, and stores a scaled difference of two floats.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GENPAR_ForceGateTrailRefreshConfig__FP27GENPAR_ForceGateTrailConfigUi.c.
 */

typedef struct UVColorRotConfig {
    float duration;                  /* 0x00 */
    unsigned char pad_04[4];         /* 0x04 */
    unsigned int color;              /* 0x08 */
    float minPitch;                  /* 0x0C */
    float maxPitch;                  /* 0x10 */
    float decay;                     /* 0x14 */
    float red;                       /* 0x18 */
    float green;                     /* 0x1C */
    float blue;                      /* 0x20 */
    float alpha;                     /* 0x24 */
    float pitchScale;                /* 0x28 */
} UVColorRotConfig;

void GENPAR_UVColorRotRefreshConfig__FP23GENPAR_UVColorRotConfigUi(UVColorRotConfig *config, unsigned int unused)
{
    config->decay = 1.0f / config->duration;
    config->red = (float)(config->color & 0xFF);
    config->green = (float)((config->color >> 8) & 0xFF);
    config->blue = (float)((config->color >> 16) & 0xFF);
    config->alpha = (float)((config->color >> 24) & 0xFF);
    config->pitchScale = (config->maxPitch - config->minPitch) * 4.6566128731e-10f;
}
