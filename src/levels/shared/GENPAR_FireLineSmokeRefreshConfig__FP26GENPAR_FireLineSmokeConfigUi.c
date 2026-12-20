/* GENPAR_FireLineSmokeRefreshConfig__FP26GENPAR_FireLineSmokeConfigUi -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Derives scaled deltas, an inverse range factor, the masked colour word and
 * the alpha float from the raw fields of a fire line smoke config.
 *
 * Adapted from rac-sac-decomp src/levels/04_skyscrapers/GENPAR_UVColorRotVelRefreshConfig__FP26GENPAR_UVColorRotVelConfigUi.c.
 */

typedef struct {
    float f00;                         /* 0x00 */
    float f04;                         /* 0x04 */
    float f08;                         /* 0x08 */
    float f0C;                         /* 0x0C */
    float f10;                         /* 0x10 */
    char pad14[4];                     /* 0x14 */
    unsigned int packed;               /* 0x18 */
    char pad1C[4];                     /* 0x1C */
    float f20, f24, f28, f2C;          /* 0x20..0x2C */
    float o30, o34, o38;               /* 0x30..0x38 */
    unsigned int o3C;                  /* 0x3C */
    float o40;                         /* 0x40 */
    float o44, o48;                    /* 0x44, 0x48 */
} GENPAR_FireLineSmokeConfig;

void GENPAR_FireLineSmokeRefreshConfig__FP26GENPAR_FireLineSmokeConfigUi(GENPAR_FireLineSmokeConfig *s, unsigned int texture)
{
    float t;

    (void)texture;
    s->o30 = (s->f04 - s->f00) * 4.656612873077393e-10f;
    s->o34 = (s->f0C - s->f08) * 4.656612873077393e-10f;
    if (s->f10 > 0.99f)
        t = 100.0f;
    else
        t = 1.0f / (1.0f - s->f10);
    s->o38 = t;
    s->o3C = s->packed & 0xFFFFFF;
    s->o40 = (float)((s->packed >> 24) & 0xFF);
    s->o44 = (s->f24 - s->f20) * 4.656612873077393e-10f;
    s->o48 = (s->f2C - s->f28) * 4.656612873077393e-10f;
}
