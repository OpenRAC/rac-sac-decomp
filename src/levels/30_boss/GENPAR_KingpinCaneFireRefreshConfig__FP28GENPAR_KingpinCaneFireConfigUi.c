/* GENPAR_KingpinCaneFireRefreshConfig__FP28GENPAR_KingpinCaneFireConfigUi -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Recomputes the derived fields of a cane fire config: a reciprocal, two
 * scaled deltas, a masked word with its top byte converted to float, and two
 * more scaled deltas.
 *
 * Adapted from rac5-sm-decomp src/levels/07_dreamtime/LEVEL_07_1F6CC8.c (same body, shifted layout).
 */

typedef struct GENPAR_KingpinCaneFireConfig {
    float a_00;
    float b_04;
    float c_08;
    char pad_0C[4];
    unsigned int packed_10;
    float d_14;
    float e_18;
    float f_1C;
    float g_20;
    float inv_24;
    float delta_28;
    unsigned int mask_2C;
    float byte_30;
    float delta_34;
    float delta_38;
} GENPAR_KingpinCaneFireConfig;

void GENPAR_KingpinCaneFireRefreshConfig__FP28GENPAR_KingpinCaneFireConfigUi(GENPAR_KingpinCaneFireConfig *cfg, unsigned int unused)
{
    unsigned int n;
    unsigned int c;

    cfg->inv_24 = 1.0f / cfg->a_00;
    cfg->delta_28 = (cfg->c_08 - cfg->b_04) * 4.6566128730773926e-10f;
    n = cfg->packed_10;
    cfg->mask_2C = n & 0x00FFFFFFu;
    c = (n >> 24) & 0xFFu;
    cfg->byte_30 = (float)c;
    cfg->delta_34 = (cfg->e_18 - cfg->d_14) * 4.6566128730773926e-10f;
    cfg->delta_38 = (cfg->g_20 - cfg->f_1C) * 4.6566128730773926e-10f;
}
