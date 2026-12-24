/* PirateMelee_Init__FP4Moby -- 956 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a melee pirate: health, navigation, the state machine with its
 * states and the one it starts in, and the model scale.
 * The scale is first filled from the model's own and then replaced by the
 * new value; the retail code does both.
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
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[2];
    Sub *sub;                   /* 0x48 */
    ApeObj *object;             /* 0x4C */
    char pad_50[4];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;   /* 0x74 */
    char pad_76[2];
    unsigned int unk_78_0 : 16; /* 0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
};

/* The placed parameters begin with the navigation data. */
typedef struct Navigate {
    char pad_00[0x34];
    int unk_34;                 /* 0x34 */
    int unk_38;                 /* 0x38 */
    int unk_3C;                 /* 0x3C */
} Navigate;

typedef struct PirateSharedExposedData {
    Navigate *navigate;         /* 0x00 */
    int unk_04;                 /* 0x04 */
    int unk_08;                 /* 0x08 */
    int unk_0C;                 /* 0x0C */
} PirateSharedExposedData;

typedef struct StateMachine {
    State *first;               /* 0x00 */
    State *current;             /* 0x04 */
    State *previous;            /* 0x08 */
    void *owner;                /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct PlainState {
    char pad_00[0xC];
} PlainState;

typedef struct ConfiguredState {
    char pad_00[0xC];
    const void *config;         /* 0x0C */
} ConfiguredState;

typedef struct BasicNavigateToPoint {
    char pad_00[0x20];
} BasicNavigateToPoint;

typedef struct AttackState {
    char pad_00[0x10];
    const void *config;         /* 0x10 */
    void *target;               /* 0x14 */
} AttackState;

typedef struct TargetState {
    char pad_00[0xC];
    const void *config;         /* 0x0C */
    void *target;               /* 0x10 */
} TargetState;

typedef struct PirateMeleeContent {
    float health;               /* 0x000 */
    char pad_004[0x38];
    StateMachine machine;       /* 0x03C */
    char navData[4];            /* 0x050 */
    ConfiguredState idle;       /* 0x054 */
    ConfiguredState unk_64;     /* 0x064 */
    BasicNavigateToPoint navigate;  /* 0x074 */
    AttackState unk_94;         /* 0x094 */
    TargetState unk_AC;         /* 0x0AC */
    PlainState unk_C0;          /* 0x0C0 */
    ConfiguredState unk_CC;     /* 0x0CC */
    BasicNavigateToPoint navigateFirst; /* 0x0DC */
    PlainState unk_FC;          /* 0x0FC */
    PlainState unk_108;         /* 0x108 */
    int unk_114;                /* 0x114 */
    char transient[4];          /* 0x118 */
} PirateMeleeContent;

extern int G_levelId;
extern const AVec3 _10AVec3Const$ONE;
extern const char D_L23_002443D0[];
extern const char D_L23_002443D8[];
extern const char D_L23_002443E8[];
extern const char D_L23_00244410[];
extern int D_L23_0020C808;

extern PirateMeleeContent *__18PirateMeleeContent(PirateMeleeContent *self);
extern void PirateMelee_PostAnimCallback__FP4Moby(Moby *self);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate, Moby *moby,
                                                                      int type, void *data);
extern int PirateShared_InitMoby__FP4MobyP23PirateSharedExposedData(Moby *moby,
                                                                    PirateSharedExposedData *data);
extern void Init__10PirateIdle(ConfiguredState *self);
extern void Add__12StateMachineP5State(StateMachine *machine, State *state);
extern void Setup__12StateMachinePvi(StateMachine *machine, void *data, int size);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void Dirty__6ApeObj(ApeObj *object);

extern void Init__20BasicNavigateToPointPC26BasicNavigateToPointConfigP8NavigateP5StateT314GoToPointFlags(
    BasicNavigateToPoint *self, const void *config, Navigate *navigate, State *next, State *fail,
    unsigned int flags);

/* Placement new: the constructor runs only for a non-null address. */
static __inline__ void Construct(PirateMeleeContent *content)
{
    if (content != 0)
        __18PirateMeleeContent(content);
}

static __inline__ void InitConfigured(ConfiguredState *state, const void *config)
{
    state->config = config;
}

static __inline__ void InitAttack(AttackState *state, const void *config, void *target)
{
    state->config = config;
    state->target = target;
}

static __inline__ void InitTarget(TargetState *state, const void *config, void *target)
{
    state->config = config;
    state->target = target;
}

static __inline__ void SetVec(AVec3 *a, float x, float y, float z)
{
    a->v.x = x;
    a->v.y = y;
    a->v.z = z;
}

/* The bool a comparison builds up: a single byte. */
typedef struct Bool {
    unsigned char value;        /* 0x00 */
} Bool;

static __inline__ unsigned char IsNear(float a, float b, float epsilon)
{
    if (!(__builtin_fabsf(a - b) < epsilon))
        return 0;
    return 1;
}

static __inline__ int IsEqual(const AVec3 *a, const AVec3 *b, float epsilon)
{
    Bool equal;

    equal.value = 0;
    if (IsNear(a->v.x, b->v.x, epsilon) && IsNear(a->v.y, b->v.y, epsilon)
        && IsNear(a->v.z, b->v.z, epsilon))
        equal.value = 1;
    return equal.value;
}

static __inline__ void SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    object->scaled = !IsEqual(&object->scale, &_10AVec3Const$ONE, 0.00001f);
    Dirty__6ApeObj(object);
}

int PirateMelee_Init__FP4Moby(Moby *self)
{
    PirateMeleeContent *content = self->state;
    Navigate *navigate = self->params;
    StateMachine *machine;
    PirateSharedExposedData shared;

    Construct(content);
    self->sub->postAnim = PirateMelee_PostAnimCallback__FP4Moby;
    content->health = ENEMYSTATS_GetHealth__FUiUib(0xBE9BF356, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    if (navigate->unk_34 == 0)
        return 0;
    if (navigate->unk_3C == 0)
        return 0;
    if (!Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(navigate, self, 1, content->navData))
        return 0;
    shared.unk_04 = navigate->unk_34;
    shared.navigate = navigate;
    shared.unk_08 = navigate->unk_38;
    shared.unk_0C = navigate->unk_3C;
    if (!PirateShared_InitMoby__FP4MobyP23PirateSharedExposedData(self, &shared))
        return 0;
    machine = &content->machine;
    machine->moby = self;
    Init__10PirateIdle(&content->idle);
    Add__12StateMachineP5State(machine, (State *)&content->idle);
    Init__20BasicNavigateToPointPC26BasicNavigateToPointConfigP8NavigateP5StateT314GoToPointFlags(
        &content->navigateFirst, D_L23_002443D8, navigate, 0, 0, 0x40);
    Add__12StateMachineP5State(machine, (State *)&content->navigateFirst);
    InitConfigured(&content->unk_64, D_L23_002443D0);
    Add__12StateMachineP5State(machine, (State *)&content->unk_64);
    Init__20BasicNavigateToPointPC26BasicNavigateToPointConfigP8NavigateP5StateT314GoToPointFlags(
        &content->navigate, D_L23_002443D8, navigate, 0, 0, 0);
    Add__12StateMachineP5State(machine, (State *)&content->navigate);
    InitConfigured(&content->unk_CC, 0);
    Add__12StateMachineP5State(machine, (State *)&content->unk_CC);
    InitAttack(&content->unk_94, D_L23_002443E8, 0);
    Add__12StateMachineP5State(machine, (State *)&content->unk_94);
    Add__12StateMachineP5State(machine, (State *)&content->unk_C0);
    InitTarget(&content->unk_AC, D_L23_00244410, 0);
    Add__12StateMachineP5State(machine, (State *)&content->unk_AC);
    Add__12StateMachineP5State(machine, (State *)&content->unk_FC);
    Add__12StateMachineP5State(machine, (State *)&content->unk_108);
    Setup__12StateMachinePvi(machine, content->transient, D_L23_0020C808);

    if (self->mode == 0)
        SetActiveState__12StateMachineP5State(machine, (State *)&content->idle);
    else if (self->mode == 2)
        SetActiveState__12StateMachineP5State(machine, (State *)&content->unk_64);
    else if (self->mode == 1)
        SetActiveState__12StateMachineP5State(machine, (State *)&content->navigateFirst);
    content->unk_114 = 0;
    self->drawFlags = 0xFFFC;
    self->unk_78_16 = 2;
    if (self->object != 0) {
        AVec3 scale;
        AVec3 value;

        scale.q = self->object->scale.q;
        SetVec(&value, 1.6f, 1.6f, 1.6f);
        scale.q = value.q;
        SetScale(self->object, &scale);
    }
    return 1;
}
