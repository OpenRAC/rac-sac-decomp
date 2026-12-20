/* JET_EffectReset__FP10JET_EffectPC16JET_EffectConfigPC4VEC3T2 -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets a jet effect's cluster state and copies two input vectors into its
 * paired slots, then fills two random lifetime values.
 *
 * Adapted from rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_2300E8.c.
 */

typedef struct JET_Effect {
    char pad00[0x30];
    float v30[3];
    float v3C[3];
    float v48[3];
    float v54[3];
    float r60[2];
} JET_Effect;

typedef struct JET_EffectConfig {
    char pad00[0x10];
} JET_EffectConfig;

extern int rand(void);
extern void FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(JET_Effect *o, const char *cfg, int n);

void JET_EffectReset__FP10JET_EffectPC16JET_EffectConfigPC4VEC3T2(JET_Effect *self, const JET_EffectConfig *cfg, const float *p1, const float *p2)
{
    unsigned int i;
    float *va;
    float *vb;
    float *vc;
    float *vd;

    FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(self, (const char *)cfg + 0x10, 2);
    va = self->v30;
    vb = self->v3C;
    vc = self->v48;
    vd = self->v54;
    va[0] = p1[0];
    va[1] = p1[1];
    va[2] = p1[2];
    vb[0] = p2[0];
    vb[1] = p2[1];
    vb[2] = p2[2];
    vc[0] = va[0];
    vc[1] = va[1];
    vc[2] = va[2];
    vd[0] = vb[0];
    vd[1] = vb[1];
    vd[2] = vb[2];
    for (i = 0; i < 2; i++) {
        self->r60[i] = (float)rand() * 4.6566128730773926e-10f;
    }
}
