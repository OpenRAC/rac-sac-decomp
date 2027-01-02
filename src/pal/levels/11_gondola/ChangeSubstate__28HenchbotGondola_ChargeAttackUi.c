/* ChangeSubstate__28HenchbotGondola_ChargeAttackUi -- 680 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Changes the substate of the charge attack: starts its animation, and sets the point to
 * run to or the end of the final lunge. The height of the copied facing direction is
 * stored and then overwritten with zero, as in the retail code.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct AnimLayer {
    char pad_00[0x10];
    float rate;                     /* 0x10 */
} AnimLayer;

typedef struct Navigate {
    char pad_00[8];
    float turnSpeed;                /* 0x08 */
    float turnAngle;                /* 0x0C */
    char pad_10[0xC];
    float speed;                    /* 0x1C */
    float unk_20;                   /* 0x20 */
    float unk_24;                   /* 0x24 */
} Navigate;

typedef struct HenchbotState {
    char pad_00[0x5C];
    Navigate navigate;              /* 0x5C */
} HenchbotState;

typedef struct Moby {
    char pad_00[0x20];
    VEC4 forward;                   /* 0x20 */
    VEC4 position;                  /* 0x30 */
    char pad_40[8];
    AnimLayer *anim;                /* 0x48 */
    char pad_4C[0xC];
    HenchbotState *state;           /* 0x58 */
} Moby;

typedef struct ChargeData {
    unsigned char unk_00;           /* 0x00 */
    float time;                     /* 0x04 */
    float timeStep;                 /* 0x08 */
    unsigned int substate;          /* 0x0C */
    VEC4 target;                    /* 0x10 */
} ChargeData;

typedef struct StateMachine {
    char pad_00[0xC];
    ChargeData *data;               /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct HenchbotGondola_ChargeAttack {
    void *vtable;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} HenchbotGondola_ChargeAttack;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart,
                                               int loop, float time);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern void HenchbotGondola_SetNavPoint__FP4MobyP4VEC4(Moby *moby, VEC4 *point);

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void StopNavigate(Navigate *navigate)
{
    navigate->speed = 0.0f;
    navigate->unk_24 = 0.0f;
    navigate->unk_20 = 0.0f;
    navigate->turnSpeed = 0.0f;
    navigate->turnAngle = 0.0f;
}

void ChangeSubstate__28HenchbotGondola_ChargeAttackUi(HenchbotGondola_ChargeAttack *self, unsigned int substate)
{
    Moby *moby = self->machine->moby;
    ChargeData *data = self->machine->data;
    HenchbotState *state = moby->state;

    moby->anim->rate = 1.0f;
    switch (substate) {
    case 0:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.2f, 0, 1, 0.0f);
        moby->anim->rate = 2.0f;
        data->unk_00 = 0;
        break;
    case 1:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 10, 0.2f, 0, 1, 0.2f);
        break;
    case 2: {
        VEC4 point;
        VEC4 direction;

        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 11, 0.2f, 0, 1, 0.0f);
        Copy(&direction, &moby->forward);
        direction.y = 0.0f;
        AddScaled(&point, &moby->position, &direction, 3.0f);
        HenchbotGondola_SetNavPoint__FP4MobyP4VEC4(moby, &point);
        break;
    }
    case 3:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 12, 0.2f, 0, 1, 0.0f);
        StopNavigate(&state->navigate);
        break;
    case 4:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 13, 0.2f, 0, 1, 0.0f);
        data->time = 0.0f;
        data->timeStep = 1.0f / (MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, 13) * 25.0f);
        AddScaled(&data->target, &moby->position, &moby->forward, 1.5f);
        break;
    case 5:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 13, 0.2f, 0, 1, 0.0f);
        data->time = 0.0f;
        break;
    }
    data->substate = substate;
}
