/* Begin__20CasinoGuard_GetClank -- 508 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the state in which a casino guard fetches Clank: a guard close enough
 * reaches for him or goes on to its next state, any other walks up to him first.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Navigate {
    char pad_00[0x45];
    unsigned char unk_45;           /* 0x45 */
} Navigate;

struct StateMachine {
    char pad_00[0xE8];
};

struct State {
    char pad_00[0x4];
};

typedef struct GuardState {
    char pad_000[0x58];
    VEC4 direction;                 /* 0x058 */
    char pad_068[0x7C];
    struct StateMachine machine;    /* 0x0E4 */
    struct State nextState;         /* 0x1CC */
} GuardState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    Navigate *navigate;             /* 0x54 */
    GuardState *state;              /* 0x58 */
} Moby;

typedef struct GetClankData {
    unsigned char inRange;          /* 0x00 */
} GetClankData;

typedef struct Brain {
    char pad_00[0xC];
    GetClankData *data;             /* 0x0C */
    Moby *moby;                     /* 0x10 */
} Brain;

typedef struct CasinoGuard_GetClankConfig {
    unsigned int walkAnim;          /* 0x00 */
    unsigned int getAnim;           /* 0x04 */
    float range;                    /* 0x08 */
} CasinoGuard_GetClankConfig;

typedef struct CasinoGuard_GetClank {
    void *next;                     /* 0x00 */
    Brain *brain;                   /* 0x04 */
    const void *vtable;             /* 0x08 */
    const CasinoGuard_GetClankConfig *config; /* 0x0C */
} CasinoGuard_GetClank;

extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern float sqrtf(float x);
extern void SetActiveState__12StateMachineP5State(struct StateMachine *machine, struct State *state);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);

static __inline__ void SubtractXZ(VEC2 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

/* Gives a vector the length one and returns the length it had. */
static __inline__ float Normalize(VEC2 *v)
{
    float length = sqrtf(v->x * v->x + v->y * v->y);
    float inv = 1.0f / length;

    v->x = inv * v->x;
    v->y = inv * v->y;
    return length;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SubtractScaled(VEC3 *v, const VEC4 *dir, float amount)
{
    v->x -= dir->x * amount;
    v->y -= dir->y * amount;
    v->z -= dir->z * amount;
}

void Begin__20CasinoGuard_GetClank(CasinoGuard_GetClank *self)
{
    Moby *moby = self->brain->moby;
    GetClankData *data = self->brain->data;
    Navigate *navigate = moby->navigate;
    GuardState *state = moby->state;
    VEC2 toClank;
    float distance;

    SubtractXZ(&toClank, ENEMYTARGET_GetTargetPos__FUi(0), &moby->pos);
    distance = Normalize(&toClank);
    if (distance <= self->config->range) {
        if (navigate->unk_45) {
            SetActiveState__12StateMachineP5State(&state->machine, &state->nextState);
        } else {
            Copy4(&state->direction, &moby->forward);
            data->inRange = 1;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->getAnim, 0.125f, 0, 1, 0.0f);
        }
    } else {
        VEC3 pos;

        Copy3(&pos, ENEMYTARGET_GetTargetPos__FUi(0));
        SubtractScaled(&pos, &moby->forward, self->config->range);
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &pos, 1);
        data->inRange = 0;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->walkAnim, 0.125f, 0, 1, 0.0f);
    }
}
