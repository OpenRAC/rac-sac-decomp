/* ChangeSubstate__24ExpatGondola_GondolaJumpUi -- 428 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Changes the substate of the jump from gondola to gondola: starts its animation, and
 * sets the target of the jump or lands on the gondola.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct Moby {
    char pad0[0x30];
    VEC4 position;
} Moby;

typedef struct JumpData {
    float timer;
    unsigned int substate;
} JumpData;

typedef struct StateContext {
    char pad0[0xC];
    JumpData *data;
    Moby *moby;
} StateContext;

typedef struct ExpatGondola_GondolaJump {
    void *vtable;
    StateContext *context;
    char pad8[8];
    float target[3];
    char pad1C[0xC];
    Moby *gondola;
    unsigned char inAir;
} ExpatGondola_GondolaJump;

extern int rand(void);
extern void ExpatShared_InitIdleAnim__FP4Mobyf(Moby *moby, float blend);
extern void ExpatGondola_SetNavPoint__FP4MobyP4VEC4(Moby *moby, VEC4 *point);
extern void ExpatGondola_LandOnGondola__FP4MobyT0(Moby *moby, Moby *gondola);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float time);

static __inline__ int RandomInt(int range)
{
    return rand() % range;
}

static __inline__ void SetPoint(VEC4 *out, const float *in, float w)
{
    out->x = in[0];
    out->y = in[1];
    out->z = in[2];
    out->w = w;
}

void ChangeSubstate__24ExpatGondola_GondolaJumpUi(ExpatGondola_GondolaJump *self, unsigned int substate)
{
    JumpData *data = self->context->data;
    Moby *moby = self->context->moby;

    data->substate = substate;
    switch (substate) {
    case 0:
        ExpatShared_InitIdleAnim__FP4Mobyf(moby, 0.12f);
        data->timer = RandomInt(25);
        break;
    case 2: {
        VEC4 point;

        SetPoint(&point, self->target, 1.0f);
        ExpatGondola_SetNavPoint__FP4MobyP4VEC4(moby, &point);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 5, 0.12f, 0, 1, 0.0f);
        break;
    }
    case 1:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 3, 0.12f, 0, 1, 0.0f);
        break;
    case 3:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 8, 0.12f, 0, 1, 0.0f);
        break;
    case 4:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 9, 0.12f, 0, 1, 0.0f);
        break;
    case 5:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 10, 0.12f, 0, 1, 0.0f);
        ExpatGondola_LandOnGondola__FP4MobyT0(moby, self->gondola);
        self->inAir = 0;
        GU_ClampToFloor__FP4VEC3fPfb(&moby->position, 0.2f, 0, 1);
        break;
    }
}
