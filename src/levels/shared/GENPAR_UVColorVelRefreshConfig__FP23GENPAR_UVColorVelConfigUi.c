/* GENPAR_UVColorVelRefreshConfig__FP23GENPAR_UVColorVelConfigUi -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the derived fields of a UV/colour velocity config: scaled deltas,
 * an inverse range factor and the unpacked alpha, from the raw fields.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_1E6CC0.c.
 */
typedef struct GENPAR_UVColorVelConfig {
    float f0, f1, f2, f3, f4, f5, f6;
    unsigned packed;          /* 0x1C */
    float f20, f24;           /* 0x20, 0x24 */
    float o28, o2C, o30, o34;
    unsigned o38;
    float o3C, o40;
} GENPAR_UVColorVelConfig;

void GENPAR_UVColorVelRefreshConfig__FP23GENPAR_UVColorVelConfigUi(GENPAR_UVColorVelConfig *s, unsigned int texture)
{
    float t;

    (void)texture;
    s->o28 = (s->f1 - s->f0) * 4.656612873077393e-10f;
    s->o2C = (s->f3 - s->f2) * 4.656612873077393e-10f;
    s->o30 = s->f5 - s->f6;
    if (s->f4 > 0.99f)
        t = 100.0f;
    else
        t = 1.0f / (1.0f - s->f4);
    s->o34 = t;
    s->o38 = s->packed & 0xFFFFFF;
    s->o3C = (float)((s->packed >> 24) & 0xFF);
    s->o40 = (s->f24 - s->f20) * 4.656612873077393e-10f;
}
