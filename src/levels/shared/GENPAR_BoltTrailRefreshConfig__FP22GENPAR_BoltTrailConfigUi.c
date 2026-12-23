/* GENPAR_BoltTrailRefreshConfig__FP22GENPAR_BoltTrailConfigUi -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Derives reciprocal and difference values from a bolt trail config and converts its
 * four packed colour bytes to floats.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GENPAR_ForceGateTrailRefreshConfig__FP27GENPAR_ForceGateTrailConfigUi.c.
 */

typedef struct {
    float f_00;
    float f_04;
    float f_08;
    float f_0C;
    unsigned int w_10;
    float f_14;
    float f_18;
    float f_1C;
    float f_20;
    float f_24;
    float f_28;
    float f_2C;
    float f_30;
} GENPAR_BoltTrailConfig;

void GENPAR_BoltTrailRefreshConfig__FP22GENPAR_BoltTrailConfigUi(GENPAR_BoltTrailConfig *p, unsigned int w)
{
    p->f_18 = 1.0f / p->f_00;
    p->f_1C = p->f_08 - p->f_0C;
    p->f_20 = p->f_04 > 0.99f ? 100.0f : 1.0f / (1.0f - p->f_04);
    p->f_24 = (float)(p->w_10 & 0xFF);
    p->f_28 = (float)((p->w_10 >> 8) & 0xFF);
    p->f_2C = (float)((p->w_10 >> 16) & 0xFF);
    p->f_30 = (float)((p->w_10 >> 24) & 0xFF);
}
