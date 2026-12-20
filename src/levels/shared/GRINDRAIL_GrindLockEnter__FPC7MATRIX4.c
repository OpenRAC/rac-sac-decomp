/* GRINDRAIL_GrindLockEnter__FPC7MATRIX4 -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters grind-lock mode at a matrix: stores the matrix position and the
 * camera constants in the grindrail state, shows the gates, switches and
 * bombs near the rail bounds and clears the state flags.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/03_kalidon/LEVEL_03_05A448.c (commit 3470a58cb).
 */

typedef struct Vec3 { float x, y, z; } Vec3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 r0, r1, r2, r3; } MATRIX4;
typedef struct State {
    char pad0[4];
    char b4;
    char b5;
    char pad6[2];
    Vec3 pos;
    float f14;
    float f18;
    float f1C;
    char b20;
    char b21;
} State;
typedef struct Tab { char pad[4]; float a; float b; char pad2[4]; float c; } Tab;
extern State g_grindrail;
extern Tab D_L03_002D8B78;
extern char g_grindrail_inGrindlock;
extern void *GrindrailController_GetBoundNearPoint__FP4VEC3T0PC4VEC3(Vec3 *outA, Vec3 *outB, const Vec3 *pos);
extern void func_L03_139078(float *out, void *bound);
extern void GrindrailGate_ShowAll__FPC4VEC3T0(Vec3 *a, Vec3 *b);
extern void GrindrailSwitch_ShowAll__FPC4VEC3T0(Vec3 *a, Vec3 *b);
extern void GrindrailBomb_ShowAll__FPC4VEC3T0(Vec3 *a, Vec3 *b);

void GRINDRAIL_GrindLockEnter__FPC7MATRIX4(const MATRIX4 *m)
{
    Vec3 a;
    Vec3 b;
    void *bound;
    Vec3 *p;

    bound = GrindrailController_GetBoundNearPoint__FP4VEC3T0PC4VEC3(&a, &b, (const Vec3 *)&m->r3);
    p = &g_grindrail.pos;
    *p = *(const Vec3 *)&m->r2;
    g_grindrail.f14 = D_L03_002D8B78.a;
    g_grindrail.f18 = D_L03_002D8B78.b;
    g_grindrail.f1C = D_L03_002D8B78.c;
    if (bound)
        func_L03_139078(&p->x, bound);
    g_grindrail_inGrindlock = 1;
    g_grindrail.b4 = 0;
    g_grindrail.b5 = 0;
    GrindrailGate_ShowAll__FPC4VEC3T0(&a, &b);
    GrindrailSwitch_ShowAll__FPC4VEC3T0(&a, &b);
    GrindrailBomb_ShowAll__FPC4VEC3T0(&a, &b);
    g_grindrail.b20 = 0;
    g_grindrail.b21 = 0;
}
