/* GENPAR_UVColorRotVelRefreshConfig__FP26GENPAR_UVColorRotVelConfigUi -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Derives scaled deltas, an inverse range factor and unpacked alpha from the
 * raw fields of a UV colour-rotation velocity config.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_1E6CC0.c.
 */

typedef struct {
    float f0, f1, f2, f3, f4, f5, f6;  /* 0x00..0x18 */
    unsigned int packed;               /* 0x1C */
    float f20, f24, f28, f2C;          /* 0x20..0x2C */
    float o30, o34, o38, o3C;          /* 0x30..0x3C */
    unsigned int o40;                  /* 0x40 */
    float o44;                         /* 0x44 */
    float o48, o4C;                    /* 0x48, 0x4C */
} GENPAR_UVColorRotVelConfig;

void GENPAR_UVColorRotVelRefreshConfig__FP26GENPAR_UVColorRotVelConfigUi(GENPAR_UVColorRotVelConfig *s, unsigned int texture)
{
    float t;

    (void)texture;
    s->o30 = (s->f1 - s->f0) * 4.656612873077393e-10f;
    s->o34 = (s->f3 - s->f2) * 4.656612873077393e-10f;
    s->o38 = s->f5 - s->f6;
    if (s->f4 > 0.99f)
        t = 100.0f;
    else
        t = 1.0f / (1.0f - s->f4);
    s->o3C = t;
    s->o40 = s->packed & 0xFFFFFF;
    s->o44 = (float)((s->packed >> 24) & 0xFF);
    s->o48 = (s->f24 - s->f20) * 4.656612873077393e-10f;
    s->o4C = (s->f2C - s->f28) * 4.656612873077393e-10f;
}
