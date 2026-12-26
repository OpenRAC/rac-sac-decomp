/* Expat_Init__FP4Moby -- 1600 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares an expat, the enemy soldier of the level. It builds the content block, joins the
 * enemy controller named in its settings, picks the shirt and the health, fills in every state
 * of its state machine (balcony, idle, alert, chase, melee, takedown, death) with its settings,
 * lists the states that apply to a balcony or a ground expat, and puts it in the world grid.
 * Returns 0 when the controller or its path is missing. The retail code also stores the joint
 * callback twice.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Moby Moby;

/* The navigation block of an expat, with its editor settings behind it. */
typedef struct Navigate {
    char pad_00[0x34];
    Moby *controller;               /* 0x34 */
    void *path;                     /* 0x38 */
    unsigned int shirtType;         /* 0x3C */
    int unk_40;
    Moby *balcony;                  /* 0x44 */
    unsigned char onBalcony;        /* 0x48 */
} Navigate;

typedef struct Sub {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);   /* 0xB0 */
    void (*modifyJoints)(Moby *moby); /* 0xB4 */
} Sub;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[8];
    unsigned int name;              /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[2];
    unsigned char shirt;            /* 0x47 */
    Sub *sub;                       /* 0x48 */
    char pad_4C[8];
    Navigate *params;               /* 0x54 */
    struct ExpatContent *content; /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xE];
    unsigned char unk_76;           /* 0x76 */
    unsigned char unk_77;           /* 0x77 */
    unsigned int field_78_0 : 16;   /* 0x78 */
    unsigned int field_78_16 : 4;
    unsigned int field_78_20 : 12;
};

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0xC];
    float floorHeight;              /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);

extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby, int seeThrough)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if (seeThrough)
        attributes |= 0x400;
    return attributes;
}

static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    return GetFormAttributes(moby, (moby->flags >> 3) & 1);
}

/* Boxes wider than one small cell go into the coarse grid. */
static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                       const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                   max, attributes);
}

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
    int unk_14;                     /* 0x14 */
} StateMachine;

typedef struct VEC2 { float x, y; } VEC2;

typedef struct AlertData {
    int unk_00;
    int unk_04;
    VEC2 pos;                       /* 0x08 */
    int alerted;                    /* 0x10 */
} AlertData;

typedef struct AlertBehaviorData {
    AlertData *alert;               /* 0x00 */
    const void *config;             /* 0x04 */
    void *path;                     /* 0x08 */
} AlertBehaviorData;

typedef struct BackAwayState {
    State base;
    Navigate *navigate;             /* 0x0C */
    const void *config;             /* 0x10 */
} BackAwayState;

typedef struct MeleeState {
    State base;
    int unk_0C;
    const void *config;             /* 0x10 */
    BackAwayState *next;            /* 0x14 */
    AlertBehaviorData *behavior;    /* 0x18 */
} MeleeState;

typedef struct ChaseState {
    State base;
    Navigate *navigate;             /* 0x0C */
    const void *config;             /* 0x10 */
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
    AlertBehaviorData *behavior;    /* 0x24 */
    unsigned int level;             /* 0x28 */
} ChaseState;

typedef struct GetHitState {
    State base;
    const void *config;             /* 0x0C */
    int unk_10;                     /* 0x10 */
} GetHitState;

typedef struct AlertState {
    State base;
    const void *config;             /* 0x0C */
    AlertData *alert;               /* 0x10 */
    int unk_14;                     /* 0x14 */
} AlertState;

typedef struct TakedownState {
    State base;
    const void *config;             /* 0x0C */
    unsigned char *slot;            /* 0x10 */
    Moby *controller;               /* 0x14 */
    void *path;                     /* 0x18 */
    AlertData *alert;               /* 0x1C */
    Navigate *navigate;             /* 0x20 */
} TakedownState;

typedef struct TangleState {
    char pad_00[0x14];
    State *next;                    /* 0x14 */
} TangleState;

typedef struct ExpatContent {
    float health;                   /* 0x000 */
    char pad_004[4];
    WorldGridTransientLink link;    /* 0x008 */
    AlertData alert;                /* 0x020 */
    AlertBehaviorData behavior;     /* 0x034 */
    char pad_040[0x14];
    StateMachine machine;           /* 0x054 */
    int unk_6C;                     /* 0x06C */
    int unk_70;
    int unk_74;                     /* 0x074 */
    int unk_78;                     /* 0x078 */
    char manipulator[0x34];         /* 0x07C */
    VEC4 unk_B0;                    /* 0x0B0 */
    int unk_C0;                     /* 0x0C0 */
    unsigned char slot;             /* 0x0C4 */
    char pad_0C5[3];
    char idle[0x18];                /* 0x0C8 */
    char suspicious[0x24];          /* 0x0E0 */
    ChaseState chase;               /* 0x104 */
    char state_130[0x2C];           /* 0x130 */
    BackAwayState backAway;         /* 0x15C */
    MeleeState melee;               /* 0x170 */
    char state_18C[0x1C];           /* 0x18C */
    char turnToTarget[0x14];        /* 0x1A8 */
    GetHitState getHit;             /* 0x1BC */
    char death[0x28];               /* 0x1D0 */
    TakedownState takedown;         /* 0x1F8 */
    TangleState tangle;             /* 0x21C */
    char respawn[0x2C];             /* 0x234 */
    AlertState takenDown;           /* 0x260 */
    char knockback[0x3C];           /* 0x278 */
    int unk_2B4;                    /* 0x2B4 */
    char transient[4];              /* 0x2B8 */
} ExpatContent;

/* Shared size of the transient state data. */
typedef struct TransientSize {
    int size;                       /* 0x00 */
} TransientSize;

extern int G_levelId;
extern VEC3 g_zeroVec3;
extern VEC4 D_L29_003BF058;
extern TransientSize D_L29_0027E140;
extern const float G_ExpatShared_ControllerRadius;
extern const char D_L29_002C01C8[];
extern const char D_L29_002C01A0[];
extern const char D_L29_003C1170[];
extern const char D_L29_002C01B0[];
extern const char D_L29_002C01C0[];
extern const char D_L29_002C01A8[];
extern const char D_L29_002C01F8[];
extern const char D_L29_002C0210[];
extern const char G_ExpatShared_ChaseConfig[];
extern const char G_ExpatShared_BackAwayConfig[];
extern const char G_ExpatShared_MeleeConfig[];
extern ExpatContent *__12ExpatContent(ExpatContent *self);
extern void Expat_PostAnimCallback__FP4Moby(Moby *self);
extern void Expat_ModifyJointsCallback__FP4Moby(Moby *self);

extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy, Navigate *navigate, float radius,
    float height);

extern void Navigate_FixLinks__FP8Navigate(Navigate *navigate);
extern void Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate, Moby *moby, int type, void *data);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern void ExpatShared_CalcShirtType__FUiPUc(unsigned int type, unsigned char *shirt);
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(void *manipulator, unsigned int bone, unsigned int mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(void *mixer, void *manipulator);
extern void Add__12StateMachineP5State(StateMachine *machine, State *state);
extern void Setup__12StateMachinePvi(StateMachine *machine, void *data, int size);
extern const void *ExpatShared_GetAlertConfig__Fv(void);
extern const void *ExpatShared_GetTurnToTargetConfig__Fv(void);
extern const void *ExpatShared_GetEnemyTakedownConfig__Fv(void);
extern const void *ExpatShared_GetNavParamsWalk__Fv(void);

extern void Init__9AlertIdlePC15AlertIdleConfigP17AlertBehaviorDataUi(void *self, const void *config,
    AlertBehaviorData *behavior, unsigned int level);

extern void Init__17BasicTurnToTargetPC23BasicTurnToTargetConfigP5State(void *self, const void *config, State *next);

extern void Init__15AlertSuspiciousPC21AlertSuspiciousConfigP17AlertBehaviorDataP8NavigateP4MobyPUcb(void *self,
    const void *config, AlertBehaviorData *behavior, Navigate *navigate, Moby *controller, unsigned char *slot, int flag);

extern void Init__12BalconyDeathPC22ReallyBasicDeathConfigP4MobyP5StateT3(void *self, const void *config,
    Moby *balcony, State *fall, State *respawn);

extern void Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(void *self, const void *config, State *next);

extern void Init__18BalconyRespawnPathP8NavigatePC14NavigateParamsUiPC4VEC3PC4Moby(void *self, Navigate *navigate,
    const void *params, unsigned int anim, const VEC3 *pos, const Moby *balcony);

extern void Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(void *self, const void *config,
    Navigate *navigate);

/* Placement new: the constructor runs only for a non-null address. */
static __inline__ void Construct(ExpatContent *content)
{
    if (content != 0)
        __12ExpatContent(content);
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

static __inline__ void InitBehavior(AlertBehaviorData *behavior, ExpatContent *content, const Navigate *navigate)
{
    if (navigate->onBalcony)
        behavior->config = D_L29_002C01C8;
    else
        behavior->config = ExpatShared_GetAlertConfig__Fv();
    behavior->alert = &content->alert;
    behavior->path = navigate->path;
}

static __inline__ void SetMoby(StateMachine *machine, Moby *moby)
{
    machine->moby = moby;
}

static __inline__ void InitChase(ChaseState *state, const void *config, Navigate *navigate, AlertBehaviorData *behavior,
    unsigned int level)
{
    state->behavior = behavior;
    state->level = level;
    state->config = config;
    state->navigate = navigate;
    state->unk_14 = 0;
    state->unk_18 = 0;
    state->unk_1C = 0;
    state->unk_20 = 0;
}

static __inline__ void InitBackAway(BackAwayState *state, const void *config, Navigate *navigate)
{
    state->config = config;
    state->navigate = navigate;
}

static __inline__ void InitMelee(MeleeState *state, const void *config, BackAwayState *next, AlertBehaviorData *behavior)
{
    state->behavior = behavior;
    state->config = config;
    state->next = next;
}

static __inline__ void InitGetHit(GetHitState *state, const void *config)
{
    state->config = config;
    state->unk_10 = 0;
}

static __inline__ void InitTangle(TangleState *state, const void *config, State *next, State *death)
{
    state->next = death;
    Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(state, config, next);
}

static __inline__ void InitTakedown(TakedownState *state, const void *config, unsigned char *slot, void *path,
    Moby *controller, AlertData *alert, Navigate *navigate)
{
    state->config = config;
    state->path = path;
    state->controller = controller;
    state->alert = alert;
    state->slot = slot;
    state->navigate = navigate;
}

static __inline__ void InitTakenDown(AlertState *state, const void *config, AlertData *alert)
{
    state->config = config;
    state->alert = alert;
    state->unk_14 = 0;
}

int Expat_Init__FP4Moby(Moby *self)
{
    Navigate *params;
    Moby *controller;
    void *path;
    float radius;
    unsigned char slot;
    const void *turnToTargetConfig;
    const void *takedownConfig;
    const void *walkParams;
    unsigned int attributes;
    ExpatContent *content;

    content = self->content;
    params = self->params;
    Construct(content);
    self->field_78_16 = 2;
    self->flags |= 0x1000;
    self->unk_76 = 0x3C;
    self->unk_77 = 0x3C;
    controller = params->controller;
    if (controller == 0)
        return 0;
    path = params->path;
    if (path == 0)
        return 0;
    radius = G_ExpatShared_ControllerRadius;
    slot = EnemyController_Add__FP4MobyT0P8Navigateff(controller, self, params, radius, radius);
    content->slot = slot;
    if (params->balcony != 0)
        params->onBalcony = 1;
    Navigate_FixLinks__FP8Navigate(params);
    Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(params, self, 0, 0);
    if (self->type->forms[self->form].name != 0x59E3B0B2)
        ExpatShared_CalcShirtType__FUiPUc(params->shirtType, &self->shirt);
    InitAlert(&content->alert, &g_zeroVec3);
    InitBehavior(&content->behavior, content, params);
    content->health = ENEMYSTATS_GetHealth__FUiUib(0xB150C270, G_levelId,
        GLOBALVARS_IsInReplayMode__Fv());
    content->unk_2B4 = 0;
    content->machine.unk_14 = 0;
    content->unk_6C = 0;
    content->unk_78 = 0;
    content->unk_B0 = D_L29_003BF058;
    content->unk_C0 = 0;
    content->unk_74 = 0;
    self->sub->modifyJoints = Expat_ModifyJointsCallback__FP4Moby;

    Init__9AlertIdlePC15AlertIdleConfigP17AlertBehaviorDataUi(content->idle, D_L29_002C01A0, &content->behavior, 2);
    turnToTargetConfig = ExpatShared_GetTurnToTargetConfig__Fv();
    Init__17BasicTurnToTargetPC23BasicTurnToTargetConfigP5State(content->turnToTarget, turnToTargetConfig,
        (State *)content->state_18C);
    Init__15AlertSuspiciousPC21AlertSuspiciousConfigP17AlertBehaviorDataP8NavigateP4MobyPUcb(content->suspicious,
        D_L29_003C1170, &content->behavior, params, 0, 0, 1);
    InitBackAway(&content->backAway, G_ExpatShared_BackAwayConfig, params);
    InitChase(&content->chase, G_ExpatShared_ChaseConfig, params, &content->behavior, 2);
    InitMelee(&content->melee, G_ExpatShared_MeleeConfig, &content->backAway, &content->behavior);
    InitGetHit(&content->getHit, D_L29_002C01B0);
    Init__12BalconyDeathPC22ReallyBasicDeathConfigP4MobyP5StateT3(content->death, D_L29_002C01C0, params->balcony,
        (State *)&content->tangle, (State *)content->respawn);
    InitTangle(&content->tangle, D_L29_002C01A8, (State *)&content->getHit, (State *)content->death);
    takedownConfig = ExpatShared_GetEnemyTakedownConfig__Fv();
    InitTakedown(&content->takedown, takedownConfig, &content->slot, params->path,
        params->controller, &content->alert, params);
    walkParams = ExpatShared_GetNavParamsWalk__Fv();
    Init__18BalconyRespawnPathP8NavigatePC14NavigateParamsUiPC4VEC3PC4Moby(content->respawn, params,
        walkParams, 3, &self->pos, params->balcony);
    InitTakenDown(&content->takenDown, D_L29_002C01F8, &content->alert);
    Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(content->knockback, D_L29_002C0210, params);

    Add__12StateMachineP5State(&content->machine, (State *)content->respawn);
    Add__12StateMachineP5State(&content->machine, (State *)content->idle);
    if (params->onBalcony) {
        Add__12StateMachineP5State(&content->machine, (State *)content->turnToTarget);
        Add__12StateMachineP5State(&content->machine, (State *)content->state_18C);
    } else {
        Add__12StateMachineP5State(&content->machine, (State *)content->suspicious);
        Add__12StateMachineP5State(&content->machine, (State *)content->state_130);
        Add__12StateMachineP5State(&content->machine, (State *)&content->chase);
        Add__12StateMachineP5State(&content->machine, (State *)&content->backAway);
        Add__12StateMachineP5State(&content->machine, (State *)&content->melee);
    }
    Add__12StateMachineP5State(&content->machine, (State *)&content->getHit);
    Add__12StateMachineP5State(&content->machine, (State *)content->death);
    Add__12StateMachineP5State(&content->machine, (State *)&content->tangle);
    Add__12StateMachineP5State(&content->machine, (State *)&content->takedown);
    Add__12StateMachineP5State(&content->machine, (State *)&content->takenDown);
    Add__12StateMachineP5State(&content->machine, (State *)content->knockback);
    SetMoby(&content->machine, self);
    Setup__12StateMachinePvi(&content->machine, content->transient, D_L29_0027E140.size);
    self->sub->modifyJoints = Expat_ModifyJointsCallback__FP4Moby;
    self->sub->postAnim = Expat_PostAnimCallback__FP4Moby;
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(content->manipulator, 0xD, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->sub, content->manipulator);
    InitTransient(&content->link, self);
    attributes = GetCollisionAttributes(self) | 0x10;
    AddTransient(&content->link, attributes);
    return 1;
}
