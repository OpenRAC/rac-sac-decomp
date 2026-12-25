/* OperaButterfly_Init__FP4Moby -- 792 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up an opera butterfly: a random entry path, wave membership, the state machine
 * with its states, the animation callbacks and the model scale. A local copy of the
 * scale is written twice and never read; the original code does this too.
 * It also gives every state the vtable of the base class before its own, tests the
 * address of the spawn function although it is never zero, and drops the results of
 * OperaShared_InitMoby and of the state machine's constructor.
 *
 * Adapted from rac-sac-decomp src/levels/18_qwark/OperaLemur_Init__FP4Moby.c.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct Moby Moby;
typedef struct State State;

typedef union AVec3 {
    u128 q;
    struct {
        float x;                /* 0x00 */
        float y;                /* 0x04 */
        float z;                /* 0x08 */
    } v;
} AVec3;

typedef struct ApeObj {
    char pad_00[0x90];
    AVec3 scale;                /* 0x90 */
    unsigned long long unk_A0_0 : 34;   /* 0xA0 */
    unsigned long long scaled : 1;
    unsigned long long unk_A0_35 : 29;
} ApeObj;

typedef struct Sub {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);   /* 0xB0 */
    void (*modifyJoints)(Moby *moby);   /* 0xB4 */
} Sub;

struct Moby {
    char pad_00[0x48];
    Sub *sub;                   /* 0x48 */
    ApeObj *object;             /* 0x4C */
    char pad_50[4];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
    unsigned int door;          /* 0x5C */
    char pad_60[4];
    unsigned int flags;         /* 0x64 */
};

typedef struct MobyLink {
    Moby *moby;                 /* 0x00 */
} MobyLink;

typedef struct WaveState {
    char pad_00[0x68];
    unsigned char count;        /* 0x68 */
} WaveState;

typedef struct OperaButterflyParams {
    char pad_00[0x34];
    int unk_34;                 /* 0x34 */
    MobyLink wave;              /* 0x38 */
    int unk_3C;                 /* 0x3C */
} OperaButterflyParams;

typedef struct OperaSharedExposedData {
    void *navigate;             /* 0x00 */
    int unk_04;                 /* 0x04 */
    int unk_08;                 /* 0x08 */
} OperaSharedExposedData;

typedef struct StateMachine {
    State *first;               /* 0x00 */
    State *current;             /* 0x04 */
    State *previous;            /* 0x08 */
    void *owner;                /* 0x0C */
    Moby *moby;                 /* 0x10 */
    void *effects;              /* 0x14 */
} StateMachine;

/* One behaviour of a character; every kind of state has its own vtable. */
struct State {
    int f0;                     /* 0x00 */
    int f4;                     /* 0x04 */
    const void *vtbl;           /* 0x08 */
};

typedef struct EnterState {
    State state;                /* 0x00 */
    const void *config;         /* 0x0C */
} EnterState;

typedef struct OperaButterflyContent {
    char pad_00[4];
    const void *vtbl;           /* 0x04 */
    char pad_08[0x30];
    StateMachine machine;       /* 0x38 */
    EnterState enter;           /* 0x50 */
    State wander;               /* 0x60 */
    State explode;              /* 0x6C */
    char transient[4];          /* 0x78 */
} OperaButterflyContent;

extern const char _vt$12EnemyContent[];
extern const char _vt$5State[];
extern const char _vt$19OperaButterflyEnter[];
extern const char _vt$20OperaButterflyWander[];
extern const char _vt$21OperaButterflyExplode[];
extern const AVec3 _10AVec3Const$ONE;
extern const char D_L18_0024C908[];
extern int D_L18_002141D4;

extern int rand(void);
extern StateMachine *__12StateMachine(StateMachine *self);
extern int OperaController_GetEnterPath__F15OperaEnterPaths(int path);
extern int OperaShared_InitMoby__FP4MobyP22OperaSharedExposedData(Moby *moby, OperaSharedExposedData *data);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *enemy, void (*spawn)(Moby *));
extern void OperaButterfly_SpawnInWave__FP4Moby(Moby *self);
extern void OperaButterfly_PostAnimCallback__FP4Moby(Moby *self);
extern void Add__12StateMachineP5State(StateMachine *machine, State *state);
extern void Setup__12StateMachinePvi(StateMachine *machine, void *data, int size);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void OperaButterfly_ModifyJointsCallback__FP4Moby(Moby *self);
extern void Dirty__6ApeObj(ApeObj *object);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

/* Builds the content in the memory the moby came with. */
static __inline__ void Construct(OperaButterflyContent *self)
{
    if (self != 0) {
        self->vtbl = _vt$12EnemyContent;
        __12StateMachine(&self->machine);
        self->machine.effects = 0;
        InitState(&self->enter.state, _vt$19OperaButterflyEnter);
        InitState(&self->wander, _vt$20OperaButterflyWander);
        InitState(&self->explode, _vt$21OperaButterflyExplode);
    }
}

/* Queues the enemy in its wave, or spawns it at once when it has none. */
static __inline__ void AddToWave(MobyLink *link, Moby *self, void (*spawn)(Moby *))
{
    if (MOBY_InitMobyLink__FP8MobyLinkb(link, 0)) {
        if (((WaveState *)link->moby->state)->count < 12)
            EnemyWave_Add__FP4MobyT0PFP4Moby_v(link->moby, self, spawn);
    } else if (spawn != 0) {
        spawn(self);
    }
}

static __inline__ void InitEnter(EnterState *state, const void *config)
{
    state->config = config;
}

static __inline__ void SetVec(AVec3 *a, float x, float y, float z)
{
    a->v.x = x;
    a->v.y = y;
    a->v.z = z;
}

static __inline__ unsigned char IsNear(float a, float b, float epsilon)
{
    if (!(__builtin_fabsf(a - b) < epsilon))
        return 0;
    return 1;
}

static __inline__ void SetUnitScale(ApeObj *object, unsigned char unit)
{
    object->scaled = !unit;
}

/* Notes whether the scale is anything but one. */
static __inline__ void UpdateUnitScale(ApeObj *object, const AVec3 *a, const AVec3 *b, float epsilon)
{
    SetUnitScale(object, IsNear(a->v.x, b->v.x, epsilon) && IsNear(a->v.y, b->v.y, epsilon)
        && IsNear(a->v.z, b->v.z, epsilon));
}

static __inline__ void SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    UpdateUnitScale(object, &object->scale, &_10AVec3Const$ONE, 0.00001f);
    Dirty__6ApeObj(object);
}

static __inline__ void Assign(AVec3 *out, float value)
{
    AVec3 v;

    SetVec(&v, value, value, value);
    out->q = v.q;
}

static __inline__ void SetUniformScale(ApeObj *object, float value)
{
    AVec3 v;

    SetVec(&v, value, value, value);
    SetScale(object, &v);
}

int OperaButterfly_Init__FP4Moby(Moby *self)
{
    OperaButterflyContent *state = self->state;
    OperaButterflyParams *params = self->params;
    StateMachine *machine;
    OperaSharedExposedData shared;

    Construct(state);
    params->unk_3C = OperaController_GetEnterPath__F15OperaEnterPaths(rand() % 14);
    self->flags |= 0x400;
    shared.unk_04 = params->unk_34;
    shared.navigate = params;
    shared.unk_08 = params->unk_3C;
    OperaShared_InitMoby__FP4MobyP22OperaSharedExposedData(self, &shared);
    if (self->door != 0)
        AddToWave(&params->wave, self, OperaButterfly_SpawnInWave__FP4Moby);
    else
        OperaButterfly_SpawnInWave__FP4Moby(self);
    machine = &state->machine;
    machine->moby = self;
    InitEnter(&state->enter, D_L18_0024C908);
    Add__12StateMachineP5State(machine, &state->enter.state);
    Add__12StateMachineP5State(machine, &state->wander);
    Add__12StateMachineP5State(machine, &state->explode);
    Setup__12StateMachinePvi(machine, state->transient, D_L18_002141D4);
    SetActiveState__12StateMachineP5State(machine, &state->enter.state);
    self->sub->postAnim = OperaButterfly_PostAnimCallback__FP4Moby;
    self->sub->modifyJoints = OperaButterfly_ModifyJointsCallback__FP4Moby;
    if (self->object != 0) {
        AVec3 scale;

        scale.q = self->object->scale.q;
        Assign(&scale, 2.5f);
        SetUniformScale(self->object, 2.5f);
    }
    return 1;
}
