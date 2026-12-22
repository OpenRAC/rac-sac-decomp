/* GCSBOMBER_IdleStatePostAnimate__FPv -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the post-animation step of the idle state.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_103278.c.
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
