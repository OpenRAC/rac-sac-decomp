/* OperaAlienLarge_Init__FP4Moby -- 968 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a large opera alien: health, wave membership, the state machine with its
 * states, the animation callback, the model scale and the distances at which the
 * model is drawn. The retail code also stores the scale, before and after it is raised,
 * in temporaries that it never reads. It also tests the address of the spawn function,
 * although it is never zero.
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

/* The bits of a float in the x component of a vector register, by way of a general register.
   Two statements: the scheduler moves other instructions between them. */
static __inline__ vfreg EeVuFromFloat(float s)
{
    vfreg t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    return r;
}

/* The x component of b added to every component of a. */
static __inline__ vfreg EeVuAddX(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vaddx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* The vector operators build their result in a temporary and assign it. */
static __inline__ void Assign(AVec3 *out, const AVec3 *v)
{
    EeVuStore(out, EeVuLoad(v));
}

typedef struct Moby Moby;
typedef struct State State;

typedef struct ModelData {
    char pad_00[0x110];
    unsigned long long flags;           /* 0x110 */
} ModelData;

typedef struct Lod {
    float distance;                     /* 0x00 */
    int unk_04;                         /* 0x04 */
} Lod;

typedef struct LodSet {
    char pad_00[0x70];
    unsigned char count;                /* 0x70 */
    char pad_71[0xB];
    ModelData *data;                    /* 0x7C */
    Lod lods[1];                        /* 0x80 */
} LodSet;

typedef struct ApeObj {
    char pad_00[0x90];
    AVec3 scale;                        /* 0x90 */
    unsigned long long unk_A0_0 : 34;   /* 0xA0 */
    unsigned long long scaled : 1;
    unsigned long long unk_A0_35 : 29;
    char pad_A8[0x24];
    LodSet *lodSet;                     /* 0xCC */
    char pad_D0[0x5C];
    float drawDistanceSquared;          /* 0x12C */
} ApeObj;

typedef struct MobySub {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);       /* 0xB0 */
} MobySub;

struct Moby {
    char pad_00[0x48];
    MobySub *sub;                           /* 0x48 */
    ApeObj *object;                     /* 0x4C */
    char pad_50[4];
    void *params;                       /* 0x54 */
    void *state;                        /* 0x58 */
    unsigned int door;                  /* 0x5C */
    char pad_60[0x14];
    unsigned short unk_74;              /* 0x74 */
    char pad_76[2];
    unsigned int unk_78_0 : 16;         /* 0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
};

typedef struct MobyLink {
    Moby *moby;                         /* 0x00 */
} MobyLink;

typedef struct WaveState {
    char pad_00[0x68];
    unsigned char count;                /* 0x68 */
} WaveState;

typedef struct OperaAlienLargeParams {
    char pad_00[0x34];
    int unk_34;                         /* 0x34 */
    MobyLink wave;                      /* 0x38 */
    int unk_3C;                         /* 0x3C */
} OperaAlienLargeParams;

typedef struct OperaSharedExposedData {
    void *navigate;                     /* 0x00 */
    int unk_04;                         /* 0x04 */
    int unk_08;                         /* 0x08 */
} OperaSharedExposedData;

typedef struct StateMachine {
    State *first;                       /* 0x00 */
    State *current;                     /* 0x04 */
    State *previous;                    /* 0x08 */
    void *owner;                        /* 0x0C */
    Moby *moby;                         /* 0x10 */
    int unk_14;                         /* 0x14 */
} StateMachine;

typedef struct EnterState {
    char pad_00[0xC];
    const void *config;                 /* 0x0C */
} EnterState;

typedef struct ConfiguredState {
    char pad_00[0xC];
    const void *config;                 /* 0x0C */
    void *target;                       /* 0x10 */
} ConfiguredState;

typedef struct NavigateState {
    char pad_00[0x20];
    const void *config;                 /* 0x20 */
} NavigateState;

typedef struct OperaAlienLargeContent {
    float health;                       /* 0x00 */
    char pad_04[0x30];
    int unk_34;                         /* 0x34 */
    StateMachine machine;               /* 0x38 */
    EnterState enter;                   /* 0x50 */
    ConfiguredState bud;                /* 0x60 */
    EnterState death;                   /* 0x74 */
    ConfiguredState chase;              /* 0x84 */
    char fire[0x18];                    /* 0x98 */
    NavigateState navigate;             /* 0xB0 */
    char last[0x10];                    /* 0xD4 */
    char transient[4];                  /* 0xE4 */
} OperaAlienLargeContent;

extern int G_levelId;
extern const AVec3 _10AVec3Const$ONE;
extern const char D_L18_0024C5E0[];
extern const char D_L18_0024C688[];
extern const char D_L18_0024C618[];
extern const char D_L18_00213F20[];
extern const char D_L18_0024C638[];
extern const char D_L18_0024C6B8[];
extern const char D_L18_0024C678[];
extern int D_L18_00213EE8;
extern OperaAlienLargeContent *__22OperaAlienLargeContent(OperaAlienLargeContent *self);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern int OperaShared_InitMoby__FP4MobyP22OperaSharedExposedData(Moby *moby, OperaSharedExposedData *data);
extern int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *enemy, void (*spawn)(Moby *));
extern void OperaAlienLarge_SpawnInWave__FP4Moby(Moby *self);
extern void OperaAlienLarge_PostAnimCallback__FP4Moby(Moby *self);
extern void Add__12StateMachineP5State(StateMachine *machine, State *state);
extern void Setup__12StateMachinePvi(StateMachine *machine, void *data, int size);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void Dirty__6ApeObj(ApeObj *object);
extern void Init__19BasicFireProjectilePC25BasicFireProjectileConfigP5State(void *self, const void *config, State *next);

extern void Init__20BasicNavigateToPointPC26BasicNavigateToPointConfigP8NavigateP5StateT314GoToPointFlags(
    void *self, const void *config, void *navigate, State *next, State *fail, unsigned int flags);

/* Placement new: the constructor runs only for a non-null address. */
static __inline__ void Construct(OperaAlienLargeContent *state)
{
    if (state != 0)
        __22OperaAlienLargeContent(state);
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

static __inline__ void InitNavigate(NavigateState *state, const void *config, const void *extra, void *navigate,
                                    State *next, State *fail, unsigned int flags)
{
    state->config = extra;
    Init__20BasicNavigateToPointPC26BasicNavigateToPointConfigP8NavigateP5StateT314GoToPointFlags(
        state, config, navigate, next, fail, flags);
}

/* A byte-sized truth value, like the C++ bool. */
typedef struct Bool8 { unsigned char value; } Bool8;

static __inline__ unsigned char IsNear(float a, float b, float epsilon)
{
    if (!(__builtin_fabsf(a - b) < epsilon))
        return 0;
    return 1;
}

static __inline__ unsigned char IsEqual(const AVec3 *a, const AVec3 *b, float epsilon)
{
    Bool8 equal;

    equal.value = 0;
    if (IsNear(a->x, b->x, epsilon) && IsNear(a->y, b->y, epsilon) && IsNear(a->z, b->z, epsilon))
        equal.value = 1;
    return equal.value;
}

/* Notes whether the scale is anything but one. */
static __inline__ void SetScale(ApeObj *object, const AVec3 *scale)
{
    Assign(&object->scale, scale);
    object->scaled = !IsEqual(&object->scale, &_10AVec3Const$ONE, 0.00001f);
    Dirty__6ApeObj(object);
}

/* The same amount added to every component. */
static __inline__ void Raise(AVec3 *out, const AVec3 *a, float amount)
{
    AVec3 t;

    EeVuStore(&t, EeVuAddX(EeVuLoad(a), EeVuFromFloat(amount)));
    Assign(out, &t);
}

static __inline__ unsigned char HasShadowLod(const ModelData *data)
{
    return data->flags >> 16;
}

static __inline__ Lod *GetLod(LodSet *set, int level)
{
    return &set->lods[level];
}

/* The distance up to which the last level of detail is drawn. */
static __inline__ void SetLastDistance(LodSet *set, float distance)
{
    int last = set->count - 1;

    if (HasShadowLod(set->data) & 1)
        last = set->count - 2;
    GetLod(set, last)->distance = distance;
}

int OperaAlienLarge_Init__FP4Moby(Moby *self)
{
    OperaAlienLargeContent *state = self->state;
    OperaAlienLargeParams *params = self->params;
    StateMachine *machine;
    OperaSharedExposedData shared;

    Construct(state);
    state->health = ENEMYSTATS_GetHealth__FUiUib(0x3DFF3804, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    shared.unk_04 = params->unk_34;
    shared.navigate = params;
    shared.unk_08 = params->unk_3C;
    OperaShared_InitMoby__FP4MobyP22OperaSharedExposedData(self, &shared);
    if (self->door != 0)
        AddToWave(&params->wave, self, OperaAlienLarge_SpawnInWave__FP4Moby);
    else
        OperaAlienLarge_SpawnInWave__FP4Moby(self);
    machine = &state->machine;
    machine->moby = self;
    InitEnter(&state->enter, D_L18_0024C5E0);
    Add__12StateMachineP5State(machine, (State *)&state->enter);
    Init__19BasicFireProjectilePC25BasicFireProjectileConfigP5State(state->fire, D_L18_0024C688, 0);
    Add__12StateMachineP5State(machine, (State *)state->fire);
    InitNavigate(&state->navigate, D_L18_00213F20, D_L18_0024C618, params, 0, 0, 4);
    Add__12StateMachineP5State(machine, (State *)&state->navigate);
    InitConfigured(&state->chase, D_L18_0024C638, &state->unk_34);
    Add__12StateMachineP5State(machine, (State *)&state->chase);
    InitEnter(&state->death, D_L18_0024C6B8);
    Add__12StateMachineP5State(machine, (State *)&state->death);
    InitConfigured(&state->bud, D_L18_0024C678, 0);
    Add__12StateMachineP5State(machine, (State *)&state->bud);
    Add__12StateMachineP5State(machine, (State *)state->last);
    Setup__12StateMachinePvi(machine, state->transient, D_L18_00213EE8);
    SetActiveState__12StateMachineP5State(machine, (State *)&state->enter);
    self->sub->postAnim = OperaAlienLarge_PostAnimCallback__FP4Moby;
    if (self->object != 0) {
        AVec3 scale;

        Assign(&scale, &self->object->scale);
        Raise(&scale, &scale, 1.5f);
        SetScale(self->object, &scale);
        if (self->object->lodSet != 0)
            SetLastDistance(self->object->lodSet, 200.0f);
        self->object->drawDistanceSquared = 40000.0f;
    }
    self->unk_78_16 = 2;
    self->unk_74 = 0xFBFE;
    return 1;
}
