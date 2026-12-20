/* JET_EffectReset__FP10JET_EffectPC16JET_EffectConfig -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets a jet effect: resets the flare cluster at the effect's offset with
 * the config's second block, then fills two floats at the effect's 0x60 slot
 * with random values scaled into the range [0, 0.5).
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1E8FB8.c.
 */

extern void FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(char *cluster, char *cfg, int count);
extern int rand(void);

void JET_EffectReset__FP10JET_EffectPC16JET_EffectConfig(char *self, char *cfg)
{
    float *p;
    float k;
    unsigned int i;

    k = 4.6566128730773926e-10f;
    FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(self, cfg + 0x10, 2);
    p = (float *)(self + 0x60);
    i = 0;
    do {
        i++;
        *p = (float)rand() * k;
        p++;
    } while (i < 2);
}
