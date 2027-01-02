/* Update__27HenchbotGondola_GondolaJumpf -- 792 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the jump of a henchbot from gondola to gondola: waits, takes off, flies along a
 * curve towards the landing place and lands.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct State {
    void *vtable;
    struct StateMachine *machine;
    int unk_08;
} State;

typedef struct Navigate {
    char pad_00[8];
    float turnSpeed;                /* 0x08 */
    float turnAngle;                /* 0x0C */
    char pad_10[0x28];
} Navigate;

typedef struct HenchbotState {
    char pad_00[0x5C];
    Navigate navigate;              /* 0x5C */
    Moby *gondola;                  /* 0x94 */
    char pad_98[0x60];
    State idle;                     /* 0xF8 */
} HenchbotState;

struct Moby {
    char pad_00[0x30];
    VEC3 position;                  /* 0x30 */
    char pad_3C[0x1C];
    HenchbotState *state;           /* 0x58 */
};

struct SpringParams;

typedef struct JumpData {
    float timer;                    /* 0x00 */
    Moby *gondola;                  /* 0x04 */
    unsigned int substate;          /* 0x08 */
    VEC3 start;                     /* 0x0C */
    VEC3 end;                       /* 0x18 */
    VEC3 middle;                    /* 0x24 */
    float time;                     /* 0x30 */
} JumpData;

typedef struct StateMachine {
    char pad_00[0xC];
    JumpData *data;                 /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct HenchbotGondola_GondolaJump {
    void *vtable;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} HenchbotGondola_GondolaJump;

extern const struct SpringParams D_L11_002C56C0;

extern int rand(void);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart,
                                               int loop, float time);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void ChangeSubstate__27HenchbotGondola_GondolaJumpUi(HenchbotGondola_GondolaJump *self, unsigned int substate);
extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(void *matrix, float *speed, float *angle,
                                                                     const VEC3 *target, const struct SpringParams *spring);
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC3 *position, float radius, unsigned int flags);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

static __inline__ int RandomInt(int range)
{
    return rand() % range;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

/* Evaluates a quadratic curve through its three control points. */
static __inline__ void Curve(VEC3 *out, const VEC3 *a, const VEC3 *b, const VEC3 *c, float t)
{
    float s = 1.0f - t;
    float wa = s * s;
    float wb = s * (2.0f * t);
    float wc = t * t;

    out->x = a->x * wa + b->x * wb + c->x * wc;
    out->y = a->y * wa + b->y * wb + c->y * wc;
    out->z = a->z * wa + b->z * wb + c->z * wc;
}

void Update__27HenchbotGondola_GondolaJumpf(HenchbotGondola_GondolaJump *self, float dt)
{
    JumpData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    HenchbotState *state = moby->state;
    int inAir = 1;

    switch (data->substate) {
    case 0:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, RandomInt(2) ? 2 : 3, 0.125f, 0, 1, 0.0f);
        }
        data->timer -= 1.0f;
        if (data->timer <= 0.0f) {
            ChangeSubstate__27HenchbotGondola_GondolaJumpUi(self, 1);
        }
        break;
    case 1:
        if (MOBY_GetMobyAnimTime__FPC4Moby(moby) > 0.2f) {
            if (state->gondola != 0) {
                Copy(&data->start, &moby->position);
                Set(&data->middle, (data->start.x + data->end.x) * 0.5f, *Min(&data->start.y, &data->end.y),
                    (data->start.z + data->end.z) * 0.5f);
                data->middle.y += 4.0f;
            }
        } else {
            inAir = 0;
        }
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            ChangeSubstate__27HenchbotGondola_GondolaJumpUi(self, 2);
        }
        /* fall through */
    case 2:
        if (inAir) {
            data->time += 1.0f / 25.0f;
            Curve(&moby->position, &data->start, &data->middle, &data->end, data->time);
            GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(
                moby, &state->navigate.turnSpeed, &state->navigate.turnAngle, &data->end, &D_L11_002C56C0);
            GU_DamageBreakables__FPC4VEC3fUi(&moby->position, 0.35f, 0);
            if (data->time >= 1.0f) {
                ChangeSubstate__27HenchbotGondola_GondolaJumpUi(self, 3);
            }
        }
        break;
    case 3:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            SetActiveState__12StateMachineP5State(self->machine, &state->idle);
        }
        break;
    }
}
