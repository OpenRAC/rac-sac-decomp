/* SwitchSubstate__9NinjaSpar17NinjaSparSubstate -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Changes the substate of a sparring ninja: starts its animation and its timer, and lets the
 * partner strike when the defence is a block.
 */

typedef struct Moby Moby;

typedef struct SparData {
    float timer;
    int substate;
    unsigned char blocking;
} SparData;

typedef struct StateContext {
    char pad0[0xC];
    SparData *data;
    Moby *moby;
} StateContext;

typedef struct NinjaSpar {
    void *vtable;
    StateContext *context;
    char pad8[0x14];
    struct NinjaSpar *partner;
} NinjaSpar;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float time);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern float GetRandomIdleTimer__9NinjaSpar(NinjaSpar *self);
extern int GetRandomDefendState__9NinjaSpar(NinjaSpar *self);

void SwitchSubstate__9NinjaSpar17NinjaSparSubstate(NinjaSpar *self, unsigned int substate)
{
    SparData *data = self->context->data;

    switch (substate) {
    case 0:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->context->moby, 2, 0.125f, 0, 1, 0.0f);
        data->timer = GetRandomIdleTimer__9NinjaSpar(self);
        break;
    case 1:
        if (GetRandomDefendState__9NinjaSpar(self) == 3) {
            data->blocking = 1;
            SwitchSubstate__9NinjaSpar17NinjaSparSubstate(self->partner, 3);
        } else {
            data->blocking = 0;
        }
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->context->moby, 1, 0.125f, 0, 1, 0.0f);
        break;
    case 2:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->context->moby, 5, 0.125f, 0, 1, 0.0f);
        break;
    case 3:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->context->moby, 8, 0.125f, 0, 1, 0.0f);
        break;
    case 4:
        data->timer = MOBY_GetMobyAnimDuration__FPC4MobyUi(self->context->moby, 7);
        break;
    case 5:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->context->moby, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 6:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->context->moby, 7, 0.125f, 0, 1, 0.0f);
        break;
    }
    data->substate = substate;
}
