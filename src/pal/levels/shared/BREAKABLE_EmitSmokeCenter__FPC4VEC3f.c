/* BREAKABLE_EmitSmokeCenter__FPC4VEC3f -- 200 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_02B770.c (commit 3470a58cb).
 */

extern float floorf(float);
extern void BLAST_EmitParticlesInSphere__FiPC19BLAST_SphereEmitteriff(float, float, int, void *, int);
extern int D_L01_0031B5F0;
extern char D_L01_002540A8[];
extern char D_L01_002540E0[];

void BREAKABLE_EmitSmokeCenter__FPC4VEC3f(float param, float *vec)
{
    struct {
        float a;
        float b;
        float c;
        float d;
        float e;
        float f;
        float g;
        void *p;
        void *q;
    } s;
    int mode = D_L01_0031B5F0;
    float n;

    s.p = D_L01_002540A8;
    s.q = D_L01_002540E0;
    s.a = vec[0];
    s.b = vec[1];
    s.c = vec[2];
    s.d = param * 0.0f;
    s.e = param * 0.1f;
    s.f = param;
    s.g = param;
    n = floorf(5.9850006f);
    if (0.0f < n) {
        BLAST_EmitParticlesInSphere__FiPC19BLAST_SphereEmitteriff(1.0f / (39.9f * (1.0f / 25.0f)), 1.0f / (39.9f * (1.0f / 25.0f)), mode, &s, (int)n);
    }
}
