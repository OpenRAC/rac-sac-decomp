/* ExpatGuard_Init__FP4Moby -- 1080 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up an expat guard: its controller, alert data, health, navigation and
 * joint manipulator, and every state of its state machine.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct Moby Moby;
typedef struct GuardParams GuardParams;

typedef struct Sub {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);     /* +0xB0 */
    void (*modifyJoints)(Moby *moby); /* +0xB4 */
} Sub;

typedef struct ApeObjVtbl {
    char pad_00[0x48];
    short thisOffset;                 /* +0x48 */
    short index;
    void (*setApe)(void *object, void *ape); /* +0x4C */
} ApeObjVtbl;

typedef struct ApeObj {
    char pad_00[0xC];
    const ApeObjVtbl *vtbl;           /* +0x0C */
} ApeObj;

typedef struct MobyForm {
    int unk_00;
    void *ape;                        /* +0x04 */
    char pad_08[0x2C];
} MobyForm;

typedef struct MobyType {
    int unk_00;
    MobyForm *forms;                  /* +0x04 */
} MobyType;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                         /* +0x30 */
    float unk_3C;
    MobyType *type;                   /* +0x40 */
    unsigned char form;               /* +0x44 */
    char pad_45[2];
    unsigned char shirt;              /* +0x47 */
    Sub *sub;                         /* +0x48 */
    ApeObj *object;                   /* +0x4C */
    char pad_50[4];
    GuardParams *params;              /* +0x54 */
    struct ExpatGuardContent *content; /* +0x58 */
    char pad_5C[8];
    unsigned int flags;               /* +0x64 */
    char pad_68[0x10];
    unsigned int unk_78_0 : 16;       /* +0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
};

struct GuardParams {
    char pad_00[0x34];
    void *alertConfig;                /* +0x34 */
    unsigned int shirtType;           /* +0x38 */
    int unk_3C;
    Moby *controller;                 /* +0x40 */
};

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                       /* +0x10 */
    int unk_14;                       /* +0x14 */
} StateMachine;

typedef struct AlertData {
    int unk_00;
    int unk_04;
    VEC2 pos;                         /* +0x08 */
    int alerted;                      /* +0x10 */
} AlertData;

typedef struct GetHit { char pad_00[0x18]; } GetHit;
typedef struct TangleVineTrap { char pad_00[0x14]; } TangleVineTrap;

typedef struct TakedownState {
    State base;
    const void *config;               /* +0x0C */
    unsigned char *slot;              /* +0x10 */
    Moby *controller;                 /* +0x14 */
    void *alertConfig;                /* +0x18 */
    AlertData *alert;                 /* +0x1C */
    GuardParams *navigate;            /* +0x20 */
} TakedownState;

typedef struct BackAwayState {
    State base;
    GuardParams *navigate;            /* +0x0C */
    const void *config;               /* +0x10 */
} BackAwayState;

typedef struct MeleeState {
    State base;
    int unk_0C;
    const void *config;               /* +0x10 */
    BackAwayState *next;              /* +0x14 */
} MeleeState;

typedef struct ChaseState {
    State base;
    GuardParams *navigate;            /* +0x0C */
    const void *config;               /* +0x10 */
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
} ChaseState;

typedef struct AlertState {
    State base;
    const void *config;               /* +0x0C */
    AlertData *alert;                 /* +0x10 */
    int unk_14;
} AlertState;

typedef struct ExpatGuardContent {
    float health;                     /* +0x000 */
    char pad_004[0x24];
    StateMachine machine;             /* +0x028 */
    char pad_040[0x18];
    int unk_58;                       /* +0x058 */
    int unk_5C;                       /* +0x05C */
    int unk_60;                       /* +0x060 */
    char pad_064[0x1C];
    float getHitDelay;                /* +0x080 */
    int navUserData;                  /* +0x084 */
    AlertData alert;                  /* +0x088 */
    int unk_9C;                       /* +0x09C */
    unsigned char unk_A0;             /* +0x0A0 */
    unsigned char unk_A1;             /* +0x0A1 */
    unsigned char slot;               /* +0x0A2 */
    char pad_0A3;
    char manipulator[0x34];           /* +0x0A4 */
    VEC4 unk_D8;                      /* +0x0D8 */
    int unk_E8;                       /* +0x0E8 */
    int alertTime;                    /* +0x0EC */
    State state_F0;                   /* +0x0F0 */
    State state_FC;                   /* +0x0FC */
    State state_108;                  /* +0x108 */
    State state_114;                  /* +0x114 */
    char state_120[0x28];             /* +0x120 */
    GetHit hitMinor;                  /* +0x148 */
    GetHit hitMajor;                  /* +0x160 */
    char knockback[0x3C];             /* +0x178 */
    State death;                      /* +0x1B4 */
    State takenDown;                  /* +0x1C0 */
    TakedownState takedown;           /* +0x1CC */
    MeleeState melee;                 /* +0x1F0 */
    BackAwayState backAway;           /* +0x208 */
    ChaseState chase;                 /* +0x21C */
    TangleVineTrap tangle;            /* +0x240 */
    AlertState suspicious;            /* +0x254 */
    int unk_26C;                      /* +0x26C */
    char transient[4];                /* +0x270 */
} ExpatGuardContent;

/* Shared size of the transient state data. */
typedef struct TransientSize {
    int size;
} TransientSize;

extern int G_levelId;
extern VEC3 g_zeroVec3;
extern VEC4 D_L10_003ACD48;
extern TransientSize D_L10_0026D5B0;
extern const char D_L10_002AE078[];
extern const char D_L10_002ADFC8[];
extern const char D_L10_002AE000[];
extern const char G_ExpatShared_MeleeConfig[];
extern const char G_ExpatShared_BackAwayConfig[];
extern const char G_ExpatShared_ChaseConfig[];

extern ExpatGuardContent *__17ExpatGuardContent(ExpatGuardContent *self);
extern void ExpatGuard_PostAnimCallback__FP4Moby(Moby *self);
extern void ExpatGuard_ModifyJointsCallback__FP4Moby(Moby *self);
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy,
    GuardParams *navigate, float radius, float height);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern void ExpatShared_CalcShirtType__FUiPUc(unsigned int type, unsigned char *shirt);
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(void *data, VEC4 *pos);
extern void Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(GuardParams *navigate,
    Moby *moby, int type, void *data);
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(void *manipulator, unsigned int bone,
    unsigned int mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(void *mixer, void *manipulator);
extern void Add__12StateMachineP5State(StateMachine *machine, State *state);
extern void Setup__12StateMachinePvi(StateMachine *machine, void *data, int size);
extern void Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(void *state,
    const void *config, GuardParams *navigate);
extern void *ExpatShared_GetHitMinorConfig__Fv(void);
extern void *ExpatShared_GetHitMajorConfig__Fv(void);
extern void *ExpatShared_GetEnemyTakedownConfig__Fv(void);
extern void Init__11BasicGetHitPC17BasicGetHitConfigP5State(GetHit *self, const void *config,
    State *next);
extern void Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(TangleVineTrap *self,
    const void *config, State *next);
extern int CHEAT_IsActive__FUi(unsigned int cheat);

/* Placement new: the constructor runs only for a non-null address. */
static __inline__ void Construct(ExpatGuardContent *content)
{
    if (content != 0)
        __17ExpatGuardContent(content);
}

/* Takes the ground plane part of a position. */
static __inline__ void Flatten(VEC2 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->z;
}

static __inline__ void InitAlert(AlertData *alert, const VEC3 *pos)
{
    alert->alerted = 0;
    Flatten(&alert->pos, pos);
    alert->unk_00 = 0;
    alert->unk_04 = 0;
}

static __inline__ void InitSuspicious(AlertState *state, const void *config, AlertData *alert)
{
    state->config = config;
    state->alert = alert;
    state->unk_14 = 0;
}

static __inline__ void InitMelee(MeleeState *state, const void *config, BackAwayState *next)
{
    state->config = config;
    state->next = next;
}

static __inline__ void InitTakedown(TakedownState *state, const void *config, unsigned char *slot,
    Moby *controller, void *alertConfig, AlertData *alert, GuardParams *navigate)
{
    state->config = config;
    state->alertConfig = alertConfig;
    state->alert = alert;
    state->controller = controller;
    state->slot = slot;
    state->navigate = navigate;
}

static __inline__ void InitBackAway(BackAwayState *state, const void *config, GuardParams *navigate)
{
    state->config = config;
    state->navigate = navigate;
}

static __inline__ void InitChase(ChaseState *state, const void *config, GuardParams *navigate)
{
    state->config = config;
    state->navigate = navigate;
    state->unk_14 = 0;
    state->unk_18 = 0;
    state->unk_1C = 0;
    state->unk_20 = 0;
}

/* Shows the model of the current form of the moby. */
static __inline__ void UpdateApe(Moby *self)
{
    if (self->object != 0) {
        const ApeObjVtbl *vtbl = self->object->vtbl;

        vtbl->setApe((char *)self->object + vtbl->thisOffset, self->type->forms[self->form].ape);
    }
}

int ExpatGuard_Init__FP4Moby(Moby *self)
{
    ExpatGuardContent *content = self->content;
    GuardParams *params = self->params;
    StateMachine *machine;
    unsigned char oldForm;

    Construct(content);
    self->unk_78_16 = 2;
    self->flags |= 0x41000;
    self->sub->postAnim = ExpatGuard_PostAnimCallback__FP4Moby;
    self->sub->modifyJoints = ExpatGuard_ModifyJointsCallback__FP4Moby;
    content->machine.unk_14 = 0;
    content->slot = EnemyController_Add__FP4MobyT0P8Navigateff(params->controller, self, params,
        0.35f, 0.35f);
    content->unk_60 = 0;
    content->unk_9C = 0;
    content->getHitDelay = 0.0f;
    content->unk_D8 = D_L10_003ACD48;
    content->unk_E8 = 0;
    content->alertTime = 0;
    content->unk_A0 = 0;
    content->unk_A1 = 0;
    InitAlert(&content->alert, &g_zeroVec3);
    content->health = ENEMYSTATS_GetHealth__FUiUib(0xECB2A677, G_levelId,
        GLOBALVARS_IsInReplayMode__Fv());
    ExpatShared_CalcShirtType__FUiPUc(params->shirtType, &self->shirt);
    NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&content->navUserData, (VEC4 *)&self->pos);
    Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(params, self, 1,
        &content->navUserData);
    content->unk_58 = 0;
    content->unk_5C = 0;
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(content->manipulator, 0xD, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->sub, content->manipulator);

    machine = &content->machine;
    Add__12StateMachineP5State(machine, &content->takenDown);
    Add__12StateMachineP5State(machine, (State *)&content->hitMinor);
    Add__12StateMachineP5State(machine, (State *)&content->hitMajor);
    Add__12StateMachineP5State(machine, &content->death);
    Add__12StateMachineP5State(machine, (State *)content->knockback);
    Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(content->knockback,
        D_L10_002AE078, params);
    Add__12StateMachineP5State(machine, &content->state_F0);
    Add__12StateMachineP5State(machine, &content->state_FC);
    Add__12StateMachineP5State(machine, &content->state_108);
    Add__12StateMachineP5State(machine, &content->state_114);
    Add__12StateMachineP5State(machine, (State *)content->state_120);
    Add__12StateMachineP5State(machine, (State *)&content->chase);
    Add__12StateMachineP5State(machine, (State *)&content->backAway);
    Add__12StateMachineP5State(machine, (State *)&content->melee);
    Add__12StateMachineP5State(machine, (State *)&content->tangle);
    Add__12StateMachineP5State(machine, (State *)&content->suspicious);
    Add__12StateMachineP5State(machine, (State *)&content->takedown);

    Init__11BasicGetHitPC17BasicGetHitConfigP5State(&content->hitMinor,
        ExpatShared_GetHitMinorConfig__Fv(), (State *)content->state_120);
    Init__11BasicGetHitPC17BasicGetHitConfigP5State(&content->hitMajor,
        ExpatShared_GetHitMajorConfig__Fv(), (State *)content->state_120);
    Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(&content->tangle, D_L10_002ADFC8,
        (State *)&content->hitMinor);
    InitSuspicious(&content->suspicious, D_L10_002AE000, &content->alert);
    InitMelee(&content->melee, G_ExpatShared_MeleeConfig, &content->backAway);
    InitTakedown(&content->takedown, ExpatShared_GetEnemyTakedownConfig__Fv(), &content->slot,
        params->controller, params->alertConfig, &content->alert, params);
    InitBackAway(&content->backAway, G_ExpatShared_BackAwayConfig, params);
    InitChase(&content->chase, G_ExpatShared_ChaseConfig, params);
    machine->moby = self;
    Setup__12StateMachinePvi(machine, content->transient, D_L10_0026D5B0.size);
    content->unk_26C = 0;

    oldForm = self->form;
    self->form = CHEAT_IsActive__FUi(9) != 0;
    if (oldForm != self->form) {
        UpdateApe(self);
    }
    return 1;
}
