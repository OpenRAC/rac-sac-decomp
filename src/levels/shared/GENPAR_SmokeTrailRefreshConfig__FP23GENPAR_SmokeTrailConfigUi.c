/* GENPAR_SmokeTrailRefreshConfig__FP23GENPAR_SmokeTrailConfigUi -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the derived fields of a smoke trail config: scaled deltas,
 * an inverse range factor and the unpacked alpha, from the raw fields.
 */

typedef struct GENPAR_SmokeTrailConfig {
    float f0, f1, f2, f3, f4, f5, f6;
    unsigned packed;          /* 0x1C */
    float f20;
    float f24, f28;           /* 0x24, 0x28 */
    float o2C, o30, o34, o38;
    unsigned o3C;
    float o40, o44;
} GENPAR_SmokeTrailConfig;

void GENPAR_SmokeTrailRefreshConfig__FP23GENPAR_SmokeTrailConfigUi(GENPAR_SmokeTrailConfig *s, unsigned int texture)
{
    float t;

    (void)texture;
    s->o2C = (s->f1 - s->f0) * 4.656612873077393e-10f;
    s->o30 = (s->f3 - s->f2) * 4.656612873077393e-10f;
    s->o34 = s->f5 - s->f6;
    if (s->f4 > 0.99f)
        t = 100.0f;
    else
        t = 1.0f / (1.0f - s->f4);
    s->o38 = t;
    s->o3C = s->packed & 0xFFFFFF;
    s->o40 = (float)((s->packed >> 24) & 0xFF);
    s->o44 = (s->f28 - s->f24) * 4.656612873077393e-10f;
}
