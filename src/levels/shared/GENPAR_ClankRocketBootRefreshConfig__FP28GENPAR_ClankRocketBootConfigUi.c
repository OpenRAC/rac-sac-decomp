/* GENPAR_ClankRocketBootRefreshConfig__FP28GENPAR_ClankRocketBootConfigUi -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Derives the values the emitter uses from the edited ones: each range becomes a
 * scale for a random integer, and the packed colour is split into its channels.
 */

/* The scale that takes a random integer to [0, 1]. */
#define RAND_SCALE 4.656612873077393e-10f

/* A packed colour, also seen as its two halves. */
typedef union PackedColor {
    unsigned int value;
    struct {
        unsigned short redGreen;
        unsigned short blueAlpha;
    } half;
} PackedColor;

typedef struct GENPAR_ClankRocketBootConfig {
    float minLife;                  /* 0x00 */
    float maxLife;                  /* 0x04 */
    float minSize;                  /* 0x08 */
    float maxSize;                  /* 0x0C */
    float field_10;                 /* 0x10 */
    PackedColor color;              /* 0x14 */
    float minSpeed;                 /* 0x18 */
    float maxSpeed;                 /* 0x1C */
    float minSpin;                  /* 0x20 */
    float maxSpin;                  /* 0x24 */
    float field_28;                 /* 0x28 */
    float lifeScale;                /* 0x2C */
    float sizeScale;                /* 0x30 */
    unsigned int alpha;             /* 0x34 */
    float red;                      /* 0x38 */
    float green;                    /* 0x3C */
    float blue;                     /* 0x40 */
    float speedScale;               /* 0x44 */
    float spinScale;                /* 0x48 */
} GENPAR_ClankRocketBootConfig;

void GENPAR_ClankRocketBootRefreshConfig__FP28GENPAR_ClankRocketBootConfigUi(GENPAR_ClankRocketBootConfig *config, unsigned int texture)
{
    unsigned int blueAlpha;

    config->lifeScale = (config->maxLife - config->minLife) * RAND_SCALE;
    config->sizeScale = (config->maxSize - config->minSize) * RAND_SCALE;
    config->alpha = (config->color.value >> 24) << 24;
    config->red = (float)(config->color.value & 0xFF);
    config->green = (float)((config->color.value >> 8) & 0xFF);
    blueAlpha = config->color.half.blueAlpha;
    config->blue = (float)(blueAlpha & 0xFF);
    config->speedScale = (config->maxSpeed - config->minSpeed) * RAND_SCALE;
    config->spinScale = (config->maxSpin - config->minSpin) * RAND_SCALE;
}
