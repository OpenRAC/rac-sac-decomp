/* OperaAlienMedium_Init__FP4Moby -- 936 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a medium opera alien: health, wave membership, the state machine with its states, the
 * animation callback, the scale of the model (one and a half more on every axis) and the distances
 * at which it is drawn. The retail code also stores the scale, before and after it is raised, in
 * temporaries that it never reads. It also tests the address of the spawn function, although it is
 * never zero.
 */

/* Single VU0 instructions on vector registers that the compiler allocates.
   A vfreg is a 128-bit integer whose uses in these helpers put it in a vector register.
   Loads and stores are plain C. */
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;

typedef unsigned int vfreg __attribute__((mode(TI)));
typedef struct VfMem { vfreg v; } VfMem;

/* A vector in memory, to and from a register: plain C, the compiler chooses lqc2 and sqc2.
   The value of a store is an EeVu... result; the address is that of an AVec3 or of a matrix row. */
static __inline__ vfreg EeVuLoad(const void *p)
{
    return ((const VfMem *)p)->v;
}

static __inline__ void EeVuStore(void *p, vfreg v)
{
    ((VfMem *)p)->v = v;
}

/* A float added to every component. */
static __inline__ vfreg EeVuAddFloat(vfreg a, float s)
{
    vfreg t;
    vfreg f;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(f) : "d"(t));
    __asm__("vaddx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(f));
    return r;
}

typedef struct Moby Moby;
typedef struct State State;

typedef struct ApeModel {
    char pad_00[0x110];
    unsigned long long flags;   /* 0x110: bit 16 = the last level is the shadow */
} ApeModel;

typedef struct DetailLevel {
    float distance;             /* 0x00 */
    int unk_04;                 /* 0x04 */
} DetailLevel;

typedef struct ApeDef {
    char pad_00[0x70];
    unsigned char count;        /* 0x70 */
    char pad_71[0xB];
    ApeModel *model;            /* 0x7C */
    DetailLevel levels[4];      /* 0x80 */
} ApeDef;

typedef struct ApeObj {
    char pad_00[0x90];
    AVec3 scale;                /* 0x90 */
    unsigned long long unk_A0_0 : 34;   /* 0xA0 */
    unsigned long long scaled : 1;
    unsigned long long unk_A0_35 : 29;
    char pad_A8[0x24];
    ApeDef *def;                /* 0xCC */
    char pad_D0[0x5C];
    float drawDistance;         /* 0x12C */
} ApeObj;

typedef struct Sub {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);   /* 0xB0 */
} Sub;

struct Moby {
    char pad_00[0x45];
    unsigned char state45;      /* 0x45 */
    char pad_46[2];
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

typedef struct OperaAlienMediumParams {
    char pad_00[0x34];
    int unk_34;                 /* 0x34 */
    MobyLink wave;              /* 0x38 */
    int unk_3C;                 /* 0x3C */
} OperaAlienMediumParams;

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

typedef struct ConfiguredState {
    char pad_00[0xC];
    const void *config;         /* 0x0C */
} ConfiguredState;

typedef struct TargetState {
    char pad_00[0xC];
    const void *config;         /* 0x0C */
    void *target;               /* 0x10 */
} TargetState;

typedef struct BasicFireProjectile {
    char pad_00[0x18];
} BasicFireProjectile;

typedef struct BasicNavigateToPoint {
    char pad_00[0x20];
} BasicNavigateToPoint;

typedef struct ApproachState {
    BasicNavigateToPoint base;  /* 0x00 */
    const void *config;         /* 0x20 */
} ApproachState;

typedef struct OperaAlienMediumContent {
    float health;               /* 0x00 */
    char pad_04[0x30];
    int unk_34;                 /* 0x34 */
    StateMachine machine;       /* 0x38 */
    ConfiguredState enter;      /* 0x50 */
    TargetState flinch;         /* 0x60 */
    ConfiguredState attack;     /* 0x74 */
    TargetState chase;          /* 0x84 */
    BasicFireProjectile fire;   /* 0x98 */
    ApproachState approach;     /* 0xB0 */
    char transient[4];          /* 0xD4 */
} OperaAlienMediumContent;

extern int G_levelId;
extern const AVec3 _10AVec3Const$ONE;
extern const char D_L18_0024C6D8[];
extern const char D_L18_0024C710[];
extern const char D_L18_0024C730[];
extern const char D_L18_0024C770[];
extern const char D_L18_0024C780[];
extern const char D_L18_0024C7B0[];
extern const char D_L18_00214030[];
extern int D_L18_00213FF0;
extern OperaAlienMediumContent *__23OperaAlienMediumContent(OperaAlienMediumContent *self);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern int OperaShared_InitMoby__FP4MobyP22OperaSharedExposedData(Moby *moby, OperaSharedExposedData *data);
extern int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *enemy, void (*spawn)(Moby *));
extern void OperaAlienMedium_SpawnInWave__FP4Moby(Moby *self);
extern void OperaAlienMedium_PostAnimCallback__FP4Moby(Moby *self);
extern void Add__12StateMachineP5State(StateMachine *machine, State *state);
extern void Setup__12StateMachinePvi(StateMachine *machine, void *data, int size);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void Dirty__6ApeObj(ApeObj *object);
extern void Init__19BasicFireProjectilePC25BasicFireProjectileConfigP5State(BasicFireProjectile *self, const void *config, State *next);

extern void Init__20BasicNavigateToPointPC26BasicNavigateToPointConfigP8NavigateP5StateT314GoToPointFlags(
    BasicNavigateToPoint *self, const void *config, void *navigate, State *next, State *fail,
    unsigned int flags);

/* Placement new: the constructor runs only for a non-null address. */
static __inline__ void Construct(OperaAlienMediumContent *state)
{
    if (state != 0)
        __23OperaAlienMediumContent(state);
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

static __inline__ void InitConfigured(ConfiguredState *state, const void *config)
{
    state->config = config;
}

static __inline__ void InitTarget(TargetState *state, const void *config, void *target)
{
    state->config = config;
    state->target = target;
}

static __inline__ void InitApproach(ApproachState *state, const void *config, void *navigate)
{
    state->config = config;
    Init__20BasicNavigateToPointPC26BasicNavigateToPointConfigP8NavigateP5StateT314GoToPointFlags(
        &state->base, D_L18_00214030, navigate, 0, 0, 4);
}

/* Adds a number to every axis. */
static __inline__ void Raise(AVec3 *self, float amount)
{
    AVec3 result;

    EeVuStore(&result, EeVuAddFloat(EeVuLoad(self), amount));
    EeVuStore(self, EeVuLoad(&result));
}

static __inline__ int HasShadowLevel(const ApeModel *model)
{
    return (unsigned char)(model->flags >> 16) & 1;
}

static __inline__ DetailLevel *Level(ApeDef *self, int i)
{
    return &self->levels[i];
}

/* The distance at which the last real level of detail stops. */
static __inline__ void SetLastDistance(ApeDef *def, float distance)
{
    int count = def->count;
    int last = HasShadowLevel(def->model) ? count - 2 : count - 1;

    Level(def, last)->distance = distance;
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
    SetUnitScale(object, IsNear(a->x, b->x, epsilon) && IsNear(a->y, b->y, epsilon)
        && IsNear(a->z, b->z, epsilon));
}

static __inline__ void SetScale(ApeObj *object, const AVec3 *scale)
{
    EeVuStore(&object->scale, EeVuLoad(scale));
    UpdateUnitScale(object, &object->scale, &_10AVec3Const$ONE, 0.00001f);
    Dirty__6ApeObj(object);
}

int OperaAlienMedium_Init__FP4Moby(Moby *self)
{
    OperaAlienMediumParams *params = self->params;
    OperaAlienMediumContent *state = self->state;
    StateMachine *machine;
    OperaSharedExposedData shared;

    Construct(state);
    state->health = ENEMYSTATS_GetHealth__FUiUib(0xD6CDABFC, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    shared.unk_04 = params->unk_34;
    shared.navigate = params;
    shared.unk_08 = params->unk_3C;
    OperaShared_InitMoby__FP4MobyP22OperaSharedExposedData(self, &shared);
    AddToWave(&params->wave, self, OperaAlienMedium_SpawnInWave__FP4Moby);
    machine = &state->machine;
    machine->moby = self;
    InitConfigured(&state->enter, D_L18_0024C6D8);
    Add__12StateMachineP5State(machine, (State *)&state->enter);
    Init__19BasicFireProjectilePC25BasicFireProjectileConfigP5State(&state->fire, D_L18_0024C780, 0);
    Add__12StateMachineP5State(machine, (State *)&state->fire);
    InitApproach(&state->approach, D_L18_0024C710, params);
    Add__12StateMachineP5State(machine, (State *)&state->approach);
    InitTarget(&state->chase, D_L18_0024C730, &state->unk_34);
    Add__12StateMachineP5State(machine, (State *)&state->chase);
    InitConfigured(&state->attack, D_L18_0024C7B0);
    Add__12StateMachineP5State(machine, (State *)&state->attack);
    InitTarget(&state->flinch, D_L18_0024C770, 0);
    Add__12StateMachineP5State(machine, (State *)&state->flinch);
    Setup__12StateMachinePvi(machine, state->transient, D_L18_00213FF0);
    if (self->state45 != 1)
        SetActiveState__12StateMachineP5State(machine, (State *)&state->enter);
    self->sub->postAnim = OperaAlienMedium_PostAnimCallback__FP4Moby;
    if (self->object != 0) {
        AVec3 scale;

        EeVuStore(&scale, EeVuLoad(&self->object->scale));
        Raise(&scale, 1.5f);
        SetScale(self->object, &scale);
        if (self->object->def != 0)
            SetLastDistance(self->object->def, 200.0f);
        self->object->drawDistance = 40000.0f;
    }
    self->unk_78_16 = 2;
    return 1;
}
