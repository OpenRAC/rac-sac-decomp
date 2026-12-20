/* GCSBOMBER_IdleStatePostAnimate__FPv -- 116 bytes. LEVEL24.REL 0x0C9408 (2 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: redundant alias:: float *target = D_L24_003A2EC8 assigned
 * inside the if, then passed once to GCSBOMBER_Shoot. Without it: first
 * difference after the prologue: with the alias removed (and cfg inlined),
 * the address of D_L24_003A2EC8 and the cfg load are no longer hoisted
 * above the call.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_103278.c (commit 3470a58cb).
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
struct Cfg {
    char pad00[0x38];
    float f38;
};

struct Obj {
    char pad00[8];
    float timer;
    char pad0C[0x230];
    struct Cfg *cfg;
};

extern float D_L24_003A2EC8[];
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern void GCSBOMBER_Shoot__FP15GCSBOMBER_ActorPC4VEC3(struct Obj *o, float *target);

void GCSBOMBER_IdleStatePostAnimate__FPv(struct Obj *o)
{
    struct Cfg *cfg;
    float *target;

    cfg = o->cfg;
    if (o->timer <= 0.0f) {
        target = D_L24_003A2EC8;
        o->timer = o->timer + cfg->f38 * MobyUtil_GetEnemyAttackDelayCoefficient__Fv();
        GCSBOMBER_Shoot__FP15GCSBOMBER_ActorPC4VEC3(o, target);
    }
}
