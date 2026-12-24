/* CHUTE_RefreshConfig__FP19CHUTE_EmitterConfig -- 992 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the interpolation state of a parachute emitter: the base and the
 * range of its scalar, scaled for a 31-bit random number, and the base and
 * the difference of each channel of its two colour pairs.
 * The alpha differences subtract a constant zero, as the retail code does.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_0FDE28.c.
 */

typedef struct CHUTE_EmitterConfig {
    float scalarMax;            /* 0x00 */
    float scalarMin;            /* 0x04 */
    char pad_08[0x18 - 0x08];
    unsigned int colorA1;       /* 0x18 */
    unsigned int colorA0;       /* 0x1C */
    unsigned int colorB1;       /* 0x20 */
    unsigned int colorB0;       /* 0x24 */
    char pad_28[4];
    float baseScalar;           /* 0x2C */
    float scalarScale;          /* 0x30 */
    float baseRedA;             /* 0x34 */
    float deltaRedA;            /* 0x38 */
    float baseGreenA;           /* 0x3C */
    float deltaGreenA;          /* 0x40 */
    float baseBlueA;            /* 0x44 */
    float deltaBlueA;           /* 0x48 */
    float deltaAlphaA;          /* 0x4C */
    float baseRedB;             /* 0x50 */
    float deltaRedB;            /* 0x54 */
    float baseGreenB;           /* 0x58 */
    float deltaGreenB;          /* 0x5C */
    float baseBlueB;            /* 0x60 */
    float deltaBlueB;           /* 0x64 */
    float deltaAlphaB;          /* 0x68 */
} CHUTE_EmitterConfig;

void CHUTE_RefreshConfig__FP19CHUTE_EmitterConfig(CHUTE_EmitterConfig *config)
{
    float redA1 = (float)(config->colorA1 & 0xFFu);
    float greenA1 = (float)((config->colorA1 >> 8) & 0xFFu);
    float blueA1 = (float)((config->colorA1 >> 16) & 0xFFu);
    float alphaA1 = (float)((config->colorA1 >> 24) & 0xFFu);
    float redA0 = (float)(config->colorA0 & 0xFFu);
    float greenA0 = (float)((config->colorA0 >> 8) & 0xFFu);
    float blueA0 = (float)((config->colorA0 >> 16) & 0xFFu);
    float redB1 = (float)(config->colorB1 & 0xFFu);
    float greenB1 = (float)((config->colorB1 >> 8) & 0xFFu);
    float blueB1 = (float)((config->colorB1 >> 16) & 0xFFu);
    float alphaB1 = (float)((config->colorB1 >> 24) & 0xFFu);
    float redB0 = (float)(config->colorB0 & 0xFFu);
    float greenB0 = (float)((config->colorB0 >> 8) & 0xFFu);
    float blueB0 = (float)((config->colorB0 >> 16) & 0xFFu);

    config->baseScalar = config->scalarMin;
    config->scalarScale = (config->scalarMax - config->scalarMin) * 4.65661287e-10f;
    config->baseRedA = redA0;
    config->deltaRedA = redA1 - redA0;
    config->baseGreenA = greenA0;
    config->deltaGreenA = greenA1 - greenA0;
    config->baseBlueA = blueA0;
    config->deltaBlueA = blueA1 - blueA0;
    config->deltaAlphaA = alphaA1 - 0.0f;
    config->baseRedB = redB0;
    config->deltaRedB = redB1 - redB0;
    config->baseGreenB = greenB0;
    config->deltaGreenB = greenB1 - greenB0;
    config->baseBlueB = blueB0;
    config->deltaBlueB = blueB1 - blueB0;
    config->deltaAlphaB = alphaB1 - 0.0f;
}
