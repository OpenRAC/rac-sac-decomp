/* GENPAR_CrateSmokeCenterRefreshConfig__FP29GENPAR_CrateSmokeCenterConfigUi -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Recomputes the derived fields of a crate smoke-center config from the raw
 * fields: an inverse range factor, two scaled deltas, a clamped inverse of the
 * spread, the packed colour without its top byte, and the top byte as alpha.
 * The second argument is not used.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_1E6CC0.c.
 */

typedef struct GENPAR_CrateSmokeCenterConfig {
    float field_00;
    float field_04;
    float field_08;
    float field_0C;
    unsigned int packed;        /* 0x10 */
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    unsigned int field_28;
    float field_2C;
    float field_30;
} GENPAR_CrateSmokeCenterConfig;

void GENPAR_CrateSmokeCenterRefreshConfig__FP29GENPAR_CrateSmokeCenterConfigUi(GENPAR_CrateSmokeCenterConfig *cfg, unsigned int unused)
{
    unsigned int alpha;
    float t;

    cfg->field_1C = 1.0f / cfg->field_00;
    cfg->field_20 = cfg->field_08 - cfg->field_0C;
    if (cfg->field_04 > 0.99f)
        t = 100.0f;
    else
        t = 1.0f / (1.0f - cfg->field_04);
    cfg->field_24 = t;
    cfg->field_28 = cfg->packed & 0xFFFFFF;
    alpha = (cfg->packed >> 24) & 0xFF;
    cfg->field_2C = (float)alpha;
    cfg->field_30 = (cfg->field_18 - cfg->field_14) * 4.656612873077393e-10f;
}
