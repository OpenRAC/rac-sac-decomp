/* OperaAlienSmall_Init__FP4Moby -- 904 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a small opera alien: constructs its content, joins the wave of the moby it is linked to
 * (or enters at once without one), registers its states with their configurations, adds 0.7 to
 * the scale of its model and lets it be drawn from farther away. The spawn callback is tested
 * although it is never null here, and the old and the new scale are also stored in temporaries
 * that are never read; the retail code does the same.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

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

/* The x component of b added to every component of a. */
static __inline__ vfreg EeVuAddX(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vaddx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(b));
    return r;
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

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct VEC3 { float x, y, z; } VEC3;

typedef union PVec3 {
    u128 q;
    VEC3 v;
} PVec3;

typedef struct PMtx {
    PVec3 row[4];                   /* 0x00 */
} PMtx;

typedef struct Color { unsigned char r, g, b, a; } Color;

typedef struct ApeDef {
    char pad_00[0x60];
    int kind;                       /* 0x60 */
} ApeDef;

typedef struct ApeObj {
    char pad_00[0xC];
    void *vtable;                   /* 0x0C */
    PMtx matrix;                    /* 0x10 */
    char pad_50[0x40];
    PVec3 scale;                    /* 0x90 */
    unsigned long flags : 34;       /* 0xA0 */
    unsigned long hasScale : 1;
    unsigned long moreFlags : 6;
    unsigned long opacity : 8;
    unsigned long lastFlags : 15;
    char pad_A8[0x24];
    ApeDef *def;                    /* 0xCC */
    char pad_D0[0x48];
    int lightMask;                  /* 0x118 */
    char pad_11C[0x14];
    Color tint;                     /* 0x130 */
} ApeObj;

extern const PVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *self);

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsNear(float a, float b, float tolerance)
{
    Bool result;

    result.value = EeAbs(a - b) < tolerance;
    return result;
}

static __inline__ Bool IsNearVec3(const PVec3 *a, const PVec3 *b, float tolerance)
{
    Bool result;

    result.value = IsNear(a->v.x, b->v.x, tolerance).value && IsNear(a->v.y, b->v.y, tolerance).value &&
                   IsNear(a->v.z, b->v.z, tolerance).value;
    return result;
}

static __inline__ void SetScale(ApeObj *self, const PVec3 *scale)
{
    self->scale.q = scale->q;
    self->hasScale = !IsNearVec3(&self->scale, &_10AVec3Const$ONE, 0.00001f).value;
    Dirty__6ApeObj(self);
}

typedef struct ApeLod {
    float distance;                 /* 0x00 */
    int unk_04;                     /* 0x04 */
} ApeLod;

typedef struct ApeFormat {
    char pad_00[0x110];
    unsigned long bits;             /* 0x110 */
} ApeFormat;

typedef struct LodDef {
    char pad_00[0x70];
    unsigned char lodCount;         /* 0x70 */
    char pad_71[0xB];
    ApeFormat *format;              /* 0x7C */
    ApeLod lods[1];                 /* 0x80 */
} LodDef;

typedef struct Moby Moby;

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnimCallback)(Moby *moby);    /* 0xB0 */
} MobyAnim;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct Navigate {
    char pad_00[0x34];
    int unk_34;                     /* 0x34 */
    MobyLink wave;                  /* 0x38 */
    int unk_3C;                     /* 0x3C */
} Navigate;

typedef struct EnemyWaveState {
    char pad_00[0x68];
    unsigned char enemyCount;       /* 0x68 */
} EnemyWaveState;

typedef struct ConfigData {
    int unk_00;                     /* 0x00 */
} ConfigData;

typedef struct State {
    int unk_00[3];                  /* 0x00 */
    const ConfigData *config;       /* 0x0C */
    void *data;                     /* 0x10 */
} State;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct OperaAlienSmallContent {
    float health;                   /* 0x00 */
    char pad_04[0x30];
    int target;                     /* 0x34 */
    StateMachine machine;           /* 0x38 */
    char pad_4C[4];
    char spawn[0x10];               /* 0x50 */
    char navigateTo[0x20];          /* 0x60 */
    char attack[0x14];              /* 0x80 */
    char getHit[0x14];              /* 0x94 */
    char death[0x10];               /* 0xA8 */
    char idle[0xC];                 /* 0xB8 */
    char transientData[4];          /* 0xC4 */
} OperaAlienSmallContent;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[2];
    MobyAnim *anim;                 /* 0x48 */
    ApeObj *object;                 /* 0x4C */
    char pad_50[4];
    Navigate *params;               /* 0x54 */
    OperaAlienSmallContent *state;  /* 0x58 */
    char pad_5C[0x1C];
    unsigned int unk_78 : 16;       /* 0x78 */
    unsigned int unk_7A : 4;
    unsigned int unk_7A_4 : 12;
};

typedef struct OperaSharedExposedData {
    Navigate *navigate;             /* 0x00 */
    int unk_04;                     /* 0x04 */
    int unk_08;                     /* 0x08 */
} OperaSharedExposedData;

typedef struct TransientSize {
    int value;                      /* 0x00 */
} TransientSize;

extern int G_levelId;
extern const ConfigData D_L18_0024C7E8;
extern const ConfigData D_L18_0024C820;
extern const ConfigData D_L18_0024C830;
extern const ConfigData D_L18_0024C870;
extern const ConfigData D_L18_0024C880;
extern TransientSize D_L18_00214100;
extern OperaAlienSmallContent *__22OperaAlienSmallContent(OperaAlienSmallContent *self);
extern void OperaAlienSmall_SpawnInWave__FP4Moby(Moby *moby);
extern void OperaAlienSmall_PostAnimCallback__FP4Moby(Moby *moby);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *enemy, void (*spawn)(Moby *));
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern int OperaShared_InitMoby__FP4MobyP22OperaSharedExposedData(Moby *moby, OperaSharedExposedData *data);
extern void Add__12StateMachineP5State(StateMachine *self, void *state);

extern void Init__20BasicNavigateToPointPC26BasicNavigateToPointConfigP8NavigateP5StateT314GoToPointFlags(
    void *self, const ConfigData *config, Navigate *navigate, void *a, void *b, int flags);

extern void Setup__12StateMachinePvi(StateMachine *self, void *data, int size);
extern void SetActiveState__12StateMachineP5State(StateMachine *self, void *state);

static __inline__ void ConstructContent(OperaAlienSmallContent *self)
{
    if (self != 0)
        __22OperaAlienSmallContent(self);
}

/* Without a wave the moby spawns at once. */
static __inline__ void SpawnInWave(MobyLink *link, Moby *self, void (*spawn)(Moby *))
{
    if (MOBY_InitMobyLink__FP8MobyLinkb(link, 0)) {
        if (((EnemyWaveState *)link->moby->state)->enemyCount < 12)
            EnemyWave_Add__FP4MobyT0PFP4Moby_v(link->moby, self, spawn);
    } else if (spawn != 0) {
        spawn(self);
    }
}

static __inline__ void SetMoby(StateMachine *self, Moby *moby)
{
    self->moby = moby;
}

static __inline__ void SetConfig(void *state, const ConfigData *config)
{
    ((State *)state)->config = config;
}

static __inline__ void SetConfigData(void *state, const ConfigData *config, void *data)
{
    ((State *)state)->config = config;
    ((State *)state)->data = data;
}

static __inline__ void AddToEach(PVec3 *self, float s)
{
    PVec3 result;

    EeVuStore(&result, EeVuAddX(EeVuLoad(self), EeVuFromFloat(s)));
    EeVuStore(self, EeVuLoad(&result));
}

static __inline__ void Enlarge(ApeObj *object, float s)
{
    PVec3 scale;

    scale.q = object->scale.q;
    AddToEach(&scale, s);
    SetScale(object, &scale);
}

static __inline__ unsigned char GetFeatures(const ApeFormat *self)
{
    return self->bits >> 16;
}

static __inline__ ApeLod *GetLod(LodDef *self, int i)
{
    return &self->lods[i];
}

static __inline__ void SetLastDistance(LodDef *self, float distance)
{
    if (self != 0) {
        int count = self->lodCount;
        int last = count - 1;

        if (GetFeatures(self->format) & 1)
            last = count - 2;
        GetLod(self, last)->distance = distance;
    }
}

int OperaAlienSmall_Init__FP4Moby(Moby *self)
{
    OperaAlienSmallContent *content = self->state;
    Navigate *navigate = self->params;

    ConstructContent(content);
    if (self->mode != 1)
        SpawnInWave(&navigate->wave, self, OperaAlienSmall_SpawnInWave__FP4Moby);
    content->health = ENEMYSTATS_GetHealth__FUiUib(0x11D1FBA9, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    {
        OperaSharedExposedData data;

        data.unk_04 = navigate->unk_34;
        data.navigate = navigate;
        data.unk_08 = navigate->unk_3C;
        OperaShared_InitMoby__FP4MobyP22OperaSharedExposedData(self, &data);
    }
    SetMoby(&content->machine, self);
    Add__12StateMachineP5State(&content->machine, content->idle);
    SetConfig(content->spawn, &D_L18_0024C7E8);
    Add__12StateMachineP5State(&content->machine, content->spawn);
    Init__20BasicNavigateToPointPC26BasicNavigateToPointConfigP8NavigateP5StateT314GoToPointFlags(
        content->navigateTo, &D_L18_0024C820, navigate, 0, 0, 4);
    Add__12StateMachineP5State(&content->machine, content->navigateTo);
    SetConfigData(content->attack, &D_L18_0024C830, &content->target);
    Add__12StateMachineP5State(&content->machine, content->attack);
    SetConfigData(content->getHit, &D_L18_0024C870, 0);
    Add__12StateMachineP5State(&content->machine, content->getHit);
    SetConfig(content->death, &D_L18_0024C880);
    Add__12StateMachineP5State(&content->machine, content->death);
    Setup__12StateMachinePvi(&content->machine, content->transientData, D_L18_00214100.value);
    if (self->mode == 0)
        SetActiveState__12StateMachineP5State(&content->machine, content->spawn);
    self->anim->postAnimCallback = OperaAlienSmall_PostAnimCallback__FP4Moby;
    if (self->object != 0) {
        Enlarge(self->object, 0.7f);
        SetLastDistance((LodDef *)self->object->def, 200.0f);
        *(float *)((char *)self->object + 0x12C) = 40000.0f;
    }
    self->unk_7A = 2;
    return 1;
}
