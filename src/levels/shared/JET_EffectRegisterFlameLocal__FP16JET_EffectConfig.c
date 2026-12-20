/* JET_EffectRegisterFlameLocal__FP16JET_EffectConfig -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * For each of the two 0x7C-byte records of the effect config, binds the
 * record's material texture from the particle texture table and registers
 * the local flame system, storing the returned handle in the record.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1E8DE8.c.
 */

extern unsigned int g_ParticleTextureHandles[];
extern int DRAW_SetMaterialTexHandle__FUii(unsigned int, unsigned int);
extern int JET_FlameLocalRegisterSystem__FUi(unsigned int);

void JET_EffectRegisterFlameLocal__FP16JET_EffectConfig(char *self)
{
    unsigned int *p;
    unsigned int *tbl;
    unsigned int i;

    i = 0;
    tbl = g_ParticleTextureHandles;
    p = (unsigned int *)(self + 0xAC);
    do {
        unsigned int idx;
        i++;
        idx = p[-1];
        p[0] = DRAW_SetMaterialTexHandle__FUii(p[0], tbl[idx]);
        *(int *)((char *)p + 0x74) = JET_FlameLocalRegisterSystem__FUi(p[0]);
        p = (unsigned int *)((char *)p + 0x7C);
    } while (i < 2);
}
