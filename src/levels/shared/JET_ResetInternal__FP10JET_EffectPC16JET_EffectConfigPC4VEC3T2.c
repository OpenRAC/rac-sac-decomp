/* JET_ResetInternal__FP10JET_EffectPC16JET_EffectConfigPC4VEC3T2 -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets a jet effect's cluster state, stores the negated second vector and
 * the first stored vector into the paired slots, then fills two random values.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_13EA10.c.
 */

typedef struct JET_Effect {
    char pad_00[0x30];
    float p[3];
    float n[3];
    float a[3];
    float b[3];
    float r[2];
} JET_Effect;

typedef struct JET_EffectConfig {
    char pad_00[0x10];
} JET_EffectConfig;

extern void FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(JET_Effect *o, const char *cfg, int n);
extern int rand(void);

void JET_ResetInternal__FP10JET_EffectPC16JET_EffectConfigPC4VEC3T2(JET_Effect *self, const JET_EffectConfig *cfg, const float *unused, const float *v)
{
    float *n;
    float *p;
    float *a;
    float *b;
    unsigned int i;

    FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(self, (const char *)cfg + 0x10, 2);
    n = self->n;
    p = self->p;
    a = self->a;
    b = self->b;
    n[0] = -v[0];
    n[1] = -v[1];
    n[2] = -v[2];
    a[0] = p[0];
    a[1] = p[1];
    a[2] = p[2];
    b[0] = n[0];
    b[1] = n[1];
    b[2] = n[2];
    for (i = 0; i < 2; i++) {
        self->r[i] = (float)rand() * 4.6566128730773926e-10f;
    }
}
