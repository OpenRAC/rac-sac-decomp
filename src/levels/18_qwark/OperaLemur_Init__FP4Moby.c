/* OperaLemur_Init__FP4Moby -- 788 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up an opera lemur: wave membership, health, the state machine with its
 * states, the animation callback and the model scale. The object's scale is first
 * copied to a local that is overwritten before it is read; the original code does
 * this too.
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
} Sub;

struct Moby {
    char pad_00[0x48];
    Sub *sub;                   /* 0x48 */
    ApeObj *object;             /* 0x4C */
    char pad_50[4];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
    unsigned int door;          /* 0x5C */
    char pad_60[0x18];
    unsigned int unk_78_0 : 16; /* 0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
};

typedef struct MobyLink {
    Moby *moby;                 /* 0x00 */
} MobyLink;

typedef struct WaveState {
    char pad_00[0x68];
    unsigned char count;        /* 0x68 */
} WaveState;

typedef struct OperaLemurParams {
    char pad_00[0x34];
    int unk_34;                 /* 0x34 */
    MobyLink wave;              /* 0x38 */
    int unk_3C;                 /* 0x3C */
} OperaLemurParams;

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
    int unk_14;                 /* 0x14 */
} StateMachine;

typedef struct EnterState {
    char pad_00[0xC];
    const void *config;         /* 0x0C */
} EnterState;

typedef struct BasicNavigateToPoint {
    char pad_00[0x20];
} BasicNavigateToPoint;

typedef struct ConfiguredState {
    char pad_00[0xC];
    const void *config;         /* 0x0C */
    void *target;               /* 0x10 */
} ConfiguredState;

typedef struct DeathState {
    char pad_00[0x20];
    const void *config;         /* 0x20 */
} DeathState;

typedef struct OperaLemurContent {
    float health;               /* 0x00 */
    char pad_04[0x30];
    int unk_34;                 /* 0x34 */
    StateMachine machine;       /* 0x38 */
    EnterState enter;           /* 0x50 */
    BasicNavigateToPoint navigate;  /* 0x60 */
    ConfiguredState chase;      /* 0x80 */
    ConfiguredState attack;     /* 0x94 */
    DeathState death;           /* 0xA8 */
    char last[0x10];            /* 0xCC */
    char transient[4];          /* 0xDC */
} OperaLemurContent;

extern int G_levelId;
extern const AVec3 _10AVec3Const$ONE;
extern const char D_L18_0024CD10[];
extern const char D_L18_0024CD48[];
extern const char D_L18_0024CD58[];
extern const char D_L18_0024CD98[];
extern const char D_L18_0024CDA8[];
extern int D_L18_00214268;

extern OperaLemurContent *__17OperaLemurContent(OperaLemurContent *self);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern int OperaShared_InitMoby__FP4MobyP22OperaSharedExposedData(Moby *moby, OperaSharedExposedData *data);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *enemy, void (*spawn)(Moby *));
extern void OperaLemur_SpawnInWave__FP4Moby(Moby *self);
extern void OperaLemur_PostAnimCallback__FP4Moby(Moby *self);
extern void Add__12StateMachineP5State(StateMachine *machine, State *state);
extern void Setup__12StateMachinePvi(StateMachine *machine, void *data, int size);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void Dirty__6ApeObj(ApeObj *object);

extern void Init__20BasicNavigateToPointPC26BasicNavigateToPointConfigP8NavigateP5StateT314GoToPointFlags(
    BasicNavigateToPoint *self, const void *config, void *navigate, State *next, State *fail,
    unsigned int flags);

/* Placement new: the constructor runs only for a non-null address. */
static __inline__ void Construct(OperaLemurContent *state)
{
    if (state != 0)
        __17OperaLemurContent(state);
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

static __inline__ void InitConfigured(ConfiguredState *state, const void *config, void *target)
{
    state->config = config;
    state->target = target;
}

static __inline__ void InitDeath(DeathState *state, const void *config)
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

int OperaLemur_Init__FP4Moby(Moby *self)
{
    OperaLemurContent *state = self->state;
    OperaLemurParams *params = self->params;
    StateMachine *machine;
    OperaSharedExposedData shared;

    Construct(state);
    AddToWave(&params->wave, self, OperaLemur_SpawnInWave__FP4Moby);
    state->health = ENEMYSTATS_GetHealth__FUiUib(0xE47802EE, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    shared.unk_04 = params->unk_34;
    shared.navigate = params;
    shared.unk_08 = params->unk_3C;
    OperaShared_InitMoby__FP4MobyP22OperaSharedExposedData(self, &shared);
    machine = &state->machine;
    machine->moby = self;
    InitEnter(&state->enter, D_L18_0024CD10);
    Add__12StateMachineP5State(machine, (State *)&state->enter);
    Init__20BasicNavigateToPointPC26BasicNavigateToPointConfigP8NavigateP5StateT314GoToPointFlags(
        &state->navigate, D_L18_0024CD48, params, 0, 0, 4);
    Add__12StateMachineP5State(machine, (State *)&state->navigate);
    InitConfigured(&state->chase, D_L18_0024CD58, &state->unk_34);
    Add__12StateMachineP5State(machine, (State *)&state->chase);
    InitConfigured(&state->attack, D_L18_0024CD98, 0);
    Add__12StateMachineP5State(machine, (State *)&state->attack);
    InitDeath(&state->death, D_L18_0024CDA8);
    Add__12StateMachineP5State(machine, (State *)&state->death);
    Add__12StateMachineP5State(machine, (State *)state->last);
    Setup__12StateMachinePvi(machine, state->transient, D_L18_00214268);
    SetActiveState__12StateMachineP5State(machine, (State *)&state->enter);
    self->sub->postAnim = OperaLemur_PostAnimCallback__FP4Moby;
    self->unk_78_16 = 2;
    if (self->object != 0) {
        AVec3 scale;
        AVec3 value;

        scale.q = self->object->scale.q;
        SetVec(&value, 2.12f, 2.12f, 2.12f);
        scale.q = value.q;
        SetScale(self->object, &scale);
    }
    return 1;
}
