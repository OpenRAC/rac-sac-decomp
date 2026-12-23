/* HenchbotA_Init__FP4Moby -- 1196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a henchbot: its navigation, controllers, health, every state of its
 * state machine and its entry in the dynamic world grid.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Lvl01Tank_Init__FP4Moby.c.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct Moby Moby;

typedef struct SubObject {
    char pad_00[0xC5];
    unsigned char unk_C5;             /* +0xC5 */
} SubObject;

typedef struct MobyObject {
    char pad_00[0x118];
    unsigned int partMask;            /* +0x118 */
} MobyObject;

typedef struct Sub {
    SubObject *object;                /* +0x00 */
    char pad_04[0xAC];
    void (*postAnim)(Moby *moby);     /* +0xB0 */
} Sub;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                    /* +0x0C */
    int blocksPlayer;                 /* +0x10 */
    int blocksCamera;                 /* +0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                  /* +0x04 */
    char pad_08[0x43];
    unsigned char category;           /* +0x4B */
} MobyType;

struct Moby {
    char pad_00[0x30];
    VEC4 pos;                         /* +0x30 */
    MobyType *type;                   /* +0x40 */
    unsigned char form;               /* +0x44 */
    unsigned char mode;               /* +0x45 */
    char pad_46[2];
    Sub *sub;                         /* +0x48 */
    MobyObject *object;               /* +0x4C */
    char pad_50[4];
    struct HenchbotParams *params;    /* +0x54 */
    struct HenchbotAContent *content; /* +0x58 */
    unsigned int unk_5C;              /* +0x5C */
    char pad_60[4];
    unsigned int flags;               /* +0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;         /* +0x74 */
    unsigned char drawDistance;       /* +0x76 */
    unsigned char updateDistance;     /* +0x77 */
    unsigned int unk_78_0 : 16;       /* +0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
};

/* The navigation data comes first, the links of the enemy follow it. */
typedef struct HenchbotParams {
    char pad_00[8];
    VEC2 unk_08;                      /* +0x08 */
    char pad_10[0x24];
    Moby *targetController;           /* +0x34 */
    Moby *collisionController;        /* +0x38 */
    void *trigger;                    /* +0x3C */
    char pad_40[8];
    Moby *wave;                       /* +0x48 */
} HenchbotParams;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;      /* +0x00 */
    char pad_04[0xA];
    unsigned char kind;                       /* +0x0E */
    unsigned char grid;                       /* +0x0F */
    const Moby *owner;                        /* +0x10 */
    struct WorldGridTransientLink **previous; /* +0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                       /* +0x10 */
} StateMachine;

/* A state that only needs its configuration. */
typedef struct ConfigState {
    State base;
    const void *config;               /* +0x0C */
} ConfigState;

typedef struct TargetState {
    State base;
    const void *config;               /* +0x0C */
    int unk_10;                       /* +0x10 */
} TargetState;

typedef struct HenchbotAContent {
    float health;                     /* +0x000 */
    const void *vtbl;                 /* +0x004 */
    WorldGridTransientLink link;      /* +0x008 */
    StateMachine machine;             /* +0x020 */
    ConfigState idle;                 /* +0x034 */
    State goToTarget;                 /* +0x044 */
    char pad_050[0x20];
    State melee;                      /* +0x070 */
    char pad_07C[0xC];
    TargetState unk_088;              /* +0x088 */
    ConfigState unk_09C;              /* +0x09C */
    State unk_0AC;                    /* +0x0AC */
    char pad_0B8[0x20];
    State unk_0D8;                    /* +0x0D8 */
    State unk_0E4;                    /* +0x0E4 */
    State unk_0F0;                    /* +0x0F0 */
    char pad_0FC[0x20];
    Moby *target;                     /* +0x11C */
    State *defaultState;              /* +0x120 */
    int collisionSlot;                /* +0x124 */
    char pad_128[4];
    int unk_12C;                      /* +0x12C */
    char transient[4];                /* +0x130 */
} HenchbotAContent;

/* Shared size of the transient state data. */
typedef struct TransientSize {
    int size;
} TransientSize;

extern int G_levelId;
extern WorldGrid G_dynaGrid[];
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(HenchbotParams *navigate,
    Moby *moby, int type, void *data);
extern void Add__12StateMachineP5State(StateMachine *machine, State *state);
extern void Setup__12StateMachinePvi(StateMachine *machine, void *data, int size);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void Init__18HenchbotGoToTargetPC24HenchbotGoToTargetConfigP8NavigateP5StateT3P4MobyUi(
    State *self, const void *config, HenchbotParams *navigate, State *arrived, State *blocked,
    Moby *target, unsigned int flags);
extern void Init__10BasicMeleePC16BasicMeleeConfigP5StateP4VEC2(State *self, const void *config,
    State *next, VEC2 *range);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern TransientSize D_L04_00289DB0;
extern const char D_L04_002CD0F8[];
extern const char D_L04_002CD138[];
extern const char D_L04_002CD170[];
extern const char D_L04_002CD180[];
extern const char D_L04_002CD190[];
extern const char D_L04_002CD1A0[];
extern const char D_L04_002CD1A8[];
extern const char D_L04_002CD1B8[];
extern void HenchbotA_PostAnimCallback__FP4Moby(Moby *moby);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *enemy, void (*spawn)(Moby *));
extern int TargetController_AddEntry__FP4MobyT0PC12TEntryVTable(Moby *controller, Moby *enemy,
    const void *handlers);
extern int CollisionController_Add__FP4MobyT0P8NavigatePC15CollisionVTable(Moby *controller,
    Moby *enemy, HenchbotParams *navigate, const void *handlers);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
    int loop, int restart, float start);
extern HenchbotAContent *__16HenchbotAContent(HenchbotAContent *self);

static __inline__ HenchbotAContent *Construct(HenchbotAContent *content)
{
    if (content != 0)
        __16HenchbotAContent(content);
    return content;
}

static __inline__ void InitConfigState(ConfigState *state, const void *config)
{
    state->config = config;
}

static __inline__ void InitTargetState(TargetState *state, const void *config, int value)
{
    state->config = config;
    state->unk_10 = value;
}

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

static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

int HenchbotA_Init__FP4Moby(Moby *self)
{
    HenchbotParams *params = self->params;
    HenchbotAContent *content = self->content;
    StateMachine *machine;

    if (self->mode == 1 && self->unk_5C != 0)
        return -1;

    Construct(content);
    self->sub->postAnim = HenchbotA_PostAnimCallback__FP4Moby;
    if (!Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(params, self, 0, 0))
        return 0;
    if (params->targetController == 0)
        return 0;
    if (params->collisionController == 0)
        return 0;
    if (params->trigger == 0)
        return 0;
    if (params->wave != 0)
        EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->wave, self, 0);

    InitTransient(&content->link, self);
    AddTransient(&content->link, GetCollisionAttributes(self) | 0x1010);
    self->drawFlags = 0xFF5A;
    if (self->object != 0)
        self->object->partMask = 0xFFFF00A5;

    if (!TargetController_AddEntry__FP4MobyT0PC12TEntryVTable(params->targetController, self,
            D_L04_002CD1A8))
        return 0;
    content->collisionSlot = CollisionController_Add__FP4MobyT0P8NavigatePC15CollisionVTable(
        params->collisionController, self, params, D_L04_002CD1B8);
    if (content->collisionSlot == 0xFF)
        return 0;

    self->drawDistance = 15;
    self->updateDistance = 30;
    content->health = ENEMYSTATS_GetHealth__FUiUib(0x8292AF4B, G_levelId,
        GLOBALVARS_IsInReplayMode__Fv());

    machine = &content->machine;
    machine->moby = self;
    Init__18HenchbotGoToTargetPC24HenchbotGoToTargetConfigP8NavigateP5StateT3P4MobyUi(
        &content->unk_0F0, D_L04_002CD180, params, &content->idle.base, &content->idle.base, 0,
        0xFFFFFFFF);
    Add__12StateMachineP5State(machine, &content->unk_0F0);
    Add__12StateMachineP5State(machine, &content->unk_0D8);
    InitConfigState(&content->idle, D_L04_002CD0F8);
    Add__12StateMachineP5State(machine, &content->idle.base);
    Init__18HenchbotGoToTargetPC24HenchbotGoToTargetConfigP8NavigateP5StateT3P4MobyUi(
        &content->goToTarget, D_L04_002CD170, params, &content->idle.base, &content->idle.base, 0,
        0xFFFFFFFF);
    Add__12StateMachineP5State(machine, &content->goToTarget);
    Init__18HenchbotGoToTargetPC24HenchbotGoToTargetConfigP8NavigateP5StateT3P4MobyUi(
        &content->unk_0AC, D_L04_002CD170, params, &content->unk_0D8, &content->unk_0D8, 0,
        0xFFFFFFFF);
    Add__12StateMachineP5State(machine, &content->unk_0AC);
    Init__10BasicMeleePC16BasicMeleeConfigP5StateP4VEC2(&content->melee, D_L04_002CD138,
        &content->goToTarget, &params->unk_08);
    Add__12StateMachineP5State(machine, &content->melee);
    InitTargetState(&content->unk_088, D_L04_002CD190, 0);
    Add__12StateMachineP5State(machine, &content->unk_088.base);
    InitConfigState(&content->unk_09C, D_L04_002CD1A0);
    Add__12StateMachineP5State(machine, &content->unk_09C.base);
    Add__12StateMachineP5State(machine, &content->unk_0E4);
    Setup__12StateMachinePvi(machine, content->transient, D_L04_00289DB0.size);

    if (self->mode == 1)
        SetActiveState__12StateMachineP5State(machine, &content->unk_0E4);
    else if (self->mode == 2)
        SetActiveState__12StateMachineP5State(machine, &content->unk_0F0);
    else
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);

    content->target = 0;
    content->defaultState = &content->idle.base;
    self->unk_78_16 = 2;
    content->unk_12C = 0;
    if (self->sub != 0 && self->sub->object != 0)
        self->sub->object->unk_C5 = 1;
    self->drawDistance = 70;
    return 1;
}
