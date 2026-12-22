/* ChangeSubstate__22FireProjectileWithTurnUi -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Changes the substate of the projectile attack with a turn: blends to its animation at
 * its own speed and restarts its timer.
 */

typedef struct AnimState {
    char pad0[0x10];
    float speed;
} AnimState;

typedef struct Moby {
    char pad0[0x48];
    AnimState *animState;
} Moby;

typedef struct FireParams {
    int aimAnim;
    int fireAnim;
    int pad8;
    int chargeAnim;
    int recoverAnim;
    int pad14[2];
    int startAnim;
    char pad20[0x14];
    float aimSpeed;
    float fireSpeed;
    float chargeSpeed;
    float recoverSpeed;
} FireParams;

typedef struct FireData {
    float timer;
    unsigned char substate;
    unsigned int flags;
} FireData;

typedef struct StateContext {
    char pad0[0xC];
    FireData *data;
    Moby *moby;
} StateContext;

typedef struct FireProjectileWithTurn {
    void *vtable;
    StateContext *context;
    int pad8;
    FireParams *params;
} FireProjectileWithTurn;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float time);

void ChangeSubstate__22FireProjectileWithTurnUi(FireProjectileWithTurn *self, unsigned int substate)
{
    FireData *data = self->context->data;
    Moby *moby = self->context->moby;

    if (data->substate == 3)
        data->flags |= 0x10;
    switch (substate) {
    case 0:
        if (self->params->startAnim != -1)
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->params->startAnim, 0.125f, 0, 1, 0.0f);
        break;
    case 1:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->params->aimAnim, 0.125f, 0, 1, 0.0f);
        moby->animState->speed = self->params->aimSpeed;
        break;
    case 2:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->params->chargeAnim, 0.125f, 0, 1, 0.0f);
        data->timer = 0.0f;
        moby->animState->speed = self->params->chargeSpeed;
        break;
    case 3:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->params->fireAnim, 0.125f, 0, 1, 0.0f);
        data->timer = 0.0f;
        data->flags |= 4;
        moby->animState->speed = self->params->fireSpeed;
        break;
    case 4:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->params->recoverAnim, 0.125f, 0, 1, 0.0f);
        moby->animState->speed = self->params->recoverSpeed;
        break;
    }
    data->substate = substate;
}
