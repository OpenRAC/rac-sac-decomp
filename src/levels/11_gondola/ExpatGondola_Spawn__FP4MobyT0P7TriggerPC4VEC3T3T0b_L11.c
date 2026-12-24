/* ExpatGondola_Spawn__FP4MobyT0P7TriggerPC4VEC3T3T0b -- 664 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates an enemy at a position, facing a direction, hands it its controllers
 * and trigger and makes it wait on its gondola.
 * The fourth components of the three axes are stored twice before the enemy is created, as in the original.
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
typedef struct Trigger Trigger;

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct StateMachine {
    char pad_00[0x30];
} StateMachine;

typedef struct Navigate {
    char pad_00[0x10];
    const Trigger *trigger;         /* 0x10 */
    char pad_14[0x20];
} Navigate;

typedef struct ExpatGondolaContent {
    char pad_000[0x20];
    Moby *combatController;         /* 0x020 */
    Moby *controller;               /* 0x024 */
    StateMachine machine;           /* 0x028 */
    Navigate navigate;              /* 0x058 */
    char pad_08C[0x10];
    unsigned char canChargeShot;    /* 0x09C */
    char pad_09D[0xFB];
    State waitOnGondola;            /* 0x198 */
    State onCarrier;                /* 0x1A4 */
} ExpatGondolaContent;

typedef struct ControllerState {
    char pad_000[0x188];
    int pendingCount;               /* 0x188 */
} ControllerState;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    void *state;                    /* 0x58 */
};

extern const VEC3 G_UpVector;
extern void ExpatGondola_LandOnGondola__FP4MobyT0(Moby *self, Moby *gondola);
extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id,
    const MATRIX4 *matrix, unsigned char mode);
extern void Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate,
    Moby *moby, int type, void *interface);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    Copy4(&m->forward, forward);
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

/* Announces one more enemy to the enemy controller. */
static __inline__ void AddPending(Moby *controller)
{
    ((ControllerState *)controller->state)->pendingCount++;
}

static __inline__ void SetPoint(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

Moby *ExpatGondola_Spawn__FP4MobyT0P7TriggerPC4VEC3T3T0b(Moby *combatController, Moby *controller,
    const Trigger *trigger, const VEC3 *position, const VEC3 *direction, Moby *gondola,
    int canChargeShot)
{
    MATRIX4 matrix;
    VEC4 forward;
    Moby *moby;

    SetPoint(&forward, direction);
    BuildBasis(&matrix, &forward, &G_UpVector);
    SetPoint(&matrix.pos, position);
    matrix.right.w = 0.0f;
    matrix.up.w = 0.0f;
    matrix.forward.w = 0.0f;
    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x1A3F3720, 0x1A3F3720, &matrix, 0);
    if (moby != 0) {
        ExpatGondolaContent *content = moby->state;

        content->combatController = combatController;
        content->controller = controller;
        AddPending(controller);
        content->canChargeShot = canChargeShot;
        content->navigate.trigger = trigger;
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(&content->navigate, moby, 0, 0);
        ExpatGondola_LandOnGondola__FP4MobyT0(moby, gondola);
        SetActiveState__12StateMachineP5State(&content->machine, &content->waitOnGondola);
    }
    return moby;
}
