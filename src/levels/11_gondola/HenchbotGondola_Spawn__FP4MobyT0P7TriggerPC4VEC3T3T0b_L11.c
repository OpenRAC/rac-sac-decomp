/* HenchbotGondola_Spawn__FP4MobyT0P7TriggerPC4VEC3T3T0b -- 696 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a gondola henchbot at a position with a facing direction, and puts it on its
 * gondola to wait. The w of the right, up and forward rows is stored twice, as in the
 * retail code.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby Moby;

typedef struct State {
    void *vtable;
    struct StateMachine *machine;
    int unk_08;
} State;

typedef struct StateMachine {
    char pad_00[0x30];
} StateMachine;

typedef struct Navigate {
    char pad_00[0x10];
    struct Trigger *trigger;        /* 0x10 */
    char pad_14[0x24];
} Navigate;

typedef struct HenchbotState {
    char pad_000[0x20];
    Moby *controller;               /* 0x020 */
    Moby *spawner;                  /* 0x024 */
    int unk_28;                     /* 0x028 */
    StateMachine machine;           /* 0x02C */
    Navigate navigate;              /* 0x05C */
    char pad_094[0xE4];
    State waitOnGondola;            /* 0x178 */
    State onCarrier;                /* 0x184 */
} HenchbotState;

typedef struct SpawnerState {
    char pad_000[0x188];
    int enemyCount;                 /* 0x188 */
} SpawnerState;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[7];
    unsigned char unk_47;           /* 0x47 */
    char pad_48[0x10];
    void *state;                    /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;       /* 0x74 */
};

extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, int group);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int hidden);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate, Moby *moby, int type, void *context);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void HenchbotGondola_LandOnGondola__FP4MobyT0(Moby *moby, Moby *gondola);

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    Copy(&m->forward, forward);
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void SetPoint(VEC4 *out, const VEC3 *in, float w)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = w;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
}

Moby *HenchbotGondola_Spawn__FP4MobyT0P7TriggerPC4VEC3T3T0b(
    Moby *controller, Moby *spawner, struct Trigger *trigger, const VEC3 *position, const VEC3 *direction,
    Moby *gondola, int hidden)
{
    MATRIX4 matrix;
    VEC4 forward;
    Moby *moby;

    SetPoint(&forward, direction, 1.0f);
    BuildBasis(&matrix, &forward, &G_UpVector);
    SetPoint(&matrix.pos, position, 1.0f);
    SetAffine(&matrix);
    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x9B68AAB9, 0x9B68AAB9, &matrix, 0);
    if (moby != 0) {
        HenchbotState *state = moby->state;

        if (hidden) {
            state->unk_28 = 1;
            moby->unk_47 = 1;
            MOBY_SetGroupVisibilityMask__FPUsUcb(&moby->drawFlags, 8, 1);
        }
        state->controller = controller;
        state->spawner = spawner;
        ((SpawnerState *)spawner->state)->enemyCount++;
        state->navigate.trigger = trigger;
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(&state->navigate, moby, 0, 0);
        HenchbotGondola_LandOnGondola__FP4MobyT0(moby, gondola);
        SetActiveState__12StateMachineP5State(&state->machine, &state->waitOnGondola);
    }
    return moby;
}
