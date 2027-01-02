/* BREAKABLE_EmitSmokePiece__FPC4VEC3f -- 200 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_02B838.c (commit 3470a58cb).
 */

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Block {
    Vec3 pos;
    float f0C;
    float f10;
    float f14;
    float f18;
    char *p1C;
    char *p20;
} Block;

extern char D_L01_002540A8[];
extern char D_L01_002540E0[];
extern char *D_L01_0031B5F0;
extern float floorf(float a0);
extern void BLAST_EmitParticlesInSphere__FiPC19BLAST_SphereEmitteriff(char *a0, Block *a1, int a2, float f12, float f13);

void BREAKABLE_EmitSmokePiece__FPC4VEC3f(Vec3 *in, float f12)
{
    Block b;
    char *s0;
    float fl;

    b.p1C = D_L01_002540A8;
    b.p20 = D_L01_002540E0;
    s0 = D_L01_0031B5F0;
    b.pos = *in;
    b.f0C = f12 * 0.0f;
    b.f10 = f12 * 0.1f;
    b.f14 = f12;
    b.f18 = f12;
    fl = floorf(3.015000343322754f);
    if (0.0f < fl) {
        BLAST_EmitParticlesInSphere__FiPC19BLAST_SphereEmitteriff(s0, &b, (int)fl, 1.0f / (20.1f * (1.0f / 25.0f)), 1.0f / (20.1f * (1.0f / 25.0f)));
    }
}
