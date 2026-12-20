/* GENPAR_DamSprayRefreshConfig__FP21GENPAR_DamSprayConfigUi -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Recomputes the derived fields of a dam spray config: a reciprocal, two
 * scaled deltas, a masked word with its top byte converted to float, and two
 * more scaled deltas.
 *
 * Adapted from rac5-sm-decomp src/levels/07_dreamtime/LEVEL_07_1F6CC8.c.
 */

typedef struct GENPAR_DamSprayConfig {
    float a_00;
    float b_04;
    float c_08;
    char pad_0C[4];
    unsigned int packed_10;
    float d_14;
    float e_18;
    float f_1C;
    float g_20;
    char pad_24[4];
    float inv_28;
    float delta_2C;
    unsigned int mask_30;
    float byte_34;
    float delta_38;
    float delta_3C;
} GENPAR_DamSprayConfig;

void GENPAR_DamSprayRefreshConfig__FP21GENPAR_DamSprayConfigUi(GENPAR_DamSprayConfig *cfg, unsigned int unused)
{
    unsigned int n;
    unsigned int c;

    cfg->inv_28 = 1.0f / cfg->a_00;
    cfg->delta_2C = (cfg->c_08 - cfg->b_04) * 4.6566128730773926e-10f;
    n = cfg->packed_10;
    cfg->mask_30 = n & 0x00FFFFFFu;
    c = (n >> 24) & 0xFFu;
    cfg->byte_34 = (float)c;
    cfg->delta_38 = (cfg->e_18 - cfg->d_14) * 4.6566128730773926e-10f;
    cfg->delta_3C = (cfg->g_20 - cfg->f_1C) * 4.6566128730773926e-10f;
}
