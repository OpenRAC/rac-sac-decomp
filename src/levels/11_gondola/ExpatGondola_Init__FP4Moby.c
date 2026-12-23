/* ExpatGondola_Init__FP4Moby -- 1204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a gondola expat: its health, joint manipulator, every state of its
 * state machine, its shirt, its place on the floor and its entry in the
 * dynamic world grid.
 *
 * Adapted from rac-sac-decomp src/levels/03_prison/Arena1CellBridge_Init__FP4Moby.c.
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
    char pad_18[0x1C];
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
    char pad_4C[0xC];
    struct ExpatGondolaContent *content; /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x10];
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
} StateMachine;

typedef struct Navigate {
    char pad_00[0x34];
} Navigate;

typedef struct BasicGetHit {
    char pad_00[0x18];
} BasicGetHit;

typedef struct BasicTurnToTarget {
    char pad_00[0x14];
} BasicTurnToTarget;

typedef struct TangleVineTrap {
    char pad_00[0x14];
} TangleVineTrap;

typedef struct GondolaJump {
    State base;
    char pad_0C[0x20];
    unsigned char unk_2C;           /* 0x2C */
    char pad_2D[3];
} GondolaJump;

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
} MeleeState;

typedef struct ChaseState {
    State base;
    Navigate *navigate;             /* 0x0C */
    const void *config;             /* 0x10 */
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
} ChaseState;

typedef struct ExpatGondolaContent {
    float health;                   /* 0x000 */
    char pad_004[4];
    WorldGridTransientLink link;    /* 0x008 */
    int unk_20;                     /* 0x020 */
    char pad_024[4];
    StateMachine machine;           /* 0x028 */
    char pad_03C[0x1C];
    Navigate navigate;              /* 0x058 */
    int unk_8C;                     /* 0x08C */
    int unk_90;                     /* 0x090 */
    int unk_94;                     /* 0x094 */
    float attackDelay;              /* 0x098 */
    char pad_09C[0xC];
    char manipulator[0x34];         /* 0x0A8 */
    VEC4 unk_DC;                    /* 0x0DC */
    int unk_EC;                     /* 0x0EC */
    int unk_F0;                     /* 0x0F0 */
    char pad_0F4[0x60];
    State idle;                     /* 0x154 */
    char reposition[0x10];          /* 0x160 */
    BasicTurnToTarget turnToTarget;      /* 0x170 */
    char fire[0x14];                /* 0x184 */
    State waitOnGondola;            /* 0x198 */
    State onCarrier;                /* 0x1A4 */
    GondolaJump jump;               /* 0x1B0 */
    char chargeShot[0x10];          /* 0x1E0 */
    BasicGetHit hitMinor;                /* 0x1F0 */
    BasicGetHit hitMajor;                /* 0x208 */
    char knockback[0x3C];           /* 0x220 */
    char death[0x10];               /* 0x25C */
    MeleeState melee;               /* 0x26C */
    BackAwayState backAway;         /* 0x284 */
    ChaseState chase;               /* 0x298 */
    TangleVineTrap tangle;          /* 0x2BC */
    int unk_2D0;                    /* 0x2D0 */
    char transient[4];              /* 0x2D4 */
} ExpatGondolaContent;

/* Shared size of the transient state data. */
typedef struct TransientSize {
    int size;                       /* 0x00 */
} TransientSize;

extern int G_levelId;
extern VEC4 D_L11_003C4130;
extern TransientSize D_L11_00284288;
extern const char D_L11_002C5120[];
extern const char D_L11_002C5138[];
extern const char D_L11_002C5118[];
extern const char G_ExpatShared_ChaseConfig[];
extern const char G_ExpatShared_BackAwayConfig[];
extern const char G_ExpatShared_MeleeConfig[];

extern void *memset(void *dst, int value, unsigned int size);
extern ExpatGondolaContent *__19ExpatGondolaContent(ExpatGondolaContent *self);
extern void ExpatGondola_PostAnimCallback__FP4Moby(Moby *self);
extern void ExpatGondola_ModifyJointsCallback__FP4Moby(Moby *self);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern void ExpatShared_CalcShirtType__FUiPUc(unsigned int type, unsigned char *shirt);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(void *manipulator, unsigned int bone,
    unsigned int mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(void *mixer, void *manipulator);
extern void Add__12StateMachineP5State(StateMachine *machine, State *state);
extern void Setup__12StateMachinePvi(StateMachine *machine, void *data, int size);
extern void *ExpatShared_GetHitMinorConfig__Fv(void);
extern void *ExpatShared_GetTurnToTargetConfig__Fv(void);
extern void Init__11BasicGetHitPC17BasicGetHitConfigP5State(BasicGetHit *self, const void *config,
    State *next);
extern void Init__23ExpatGondola_Reposition(void *self);
extern void Init__17ExpatGondola_Fire(void *self);
extern void Init__23ExpatGondola_ChargeShot(void *self);
extern void Init__17BasicTurnToTargetPC23BasicTurnToTargetConfigP5State(BasicTurnToTarget *self,
    const void *config, State *next);
extern void Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(void *self,
    const void *config, Navigate *navigate);
extern void Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(TangleVineTrap *self,
    const void *config, State *next);

/* Placement new: the constructor runs only for a non-null address. */
static __inline__ void Construct(ExpatGondolaContent *content)
{
    if (content != 0)
        __19ExpatGondolaContent(content);
}

static __inline__ void InitChase(ChaseState *state, const void *config, Navigate *navigate)
{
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

static __inline__ void InitMelee(MeleeState *state, const void *config, BackAwayState *next)
{
    state->config = config;
    state->next = next;
}

static __inline__ void InitJump(GondolaJump *state)
{
    state->unk_2C = 0;
}

int ExpatGondola_Init__FP4Moby(Moby *self)
{
    ExpatGondolaContent *content = self->content;
    StateMachine *machine;

    Construct(content);
    memset(&content->navigate, 0, sizeof(Navigate));
    self->field_78_16 = 2;
    self->flags |= 0x41000;
    content->unk_8C = 0xFF;
    content->unk_F0 = 0;
    content->unk_20 = 0;
    content->unk_90 = 0;
    content->unk_DC = D_L11_003C4130;
    content->unk_EC = 0;
    content->unk_94 = 0;
    content->attackDelay = MobyUtil_GetEnemyAttackDelayCoefficient__Fv() * 25.0f;
    content->health = ENEMYSTATS_GetHealth__FUiUib(0x1A3F3720, G_levelId,
        GLOBALVARS_IsInReplayMode__Fv());
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(content->manipulator, 0xD, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->sub, content->manipulator);
    self->sub->postAnim = ExpatGondola_PostAnimCallback__FP4Moby;
    self->sub->modifyJoints = ExpatGondola_ModifyJointsCallback__FP4Moby;

    machine = &content->machine;
    Add__12StateMachineP5State(machine, &content->waitOnGondola);
    Add__12StateMachineP5State(machine, &content->onCarrier);
    Add__12StateMachineP5State(machine, (State *)&content->hitMinor);
    Init__11BasicGetHitPC17BasicGetHitConfigP5State(&content->hitMinor,
        ExpatShared_GetHitMinorConfig__Fv(), &content->idle);
    Add__12StateMachineP5State(machine, (State *)&content->hitMajor);
    Init__11BasicGetHitPC17BasicGetHitConfigP5State(&content->hitMajor, D_L11_002C5120,
        &content->idle);
    Add__12StateMachineP5State(machine, (State *)content->death);
    Add__12StateMachineP5State(machine, &content->idle);
    Add__12StateMachineP5State(machine, (State *)content->reposition);
    Init__23ExpatGondola_Reposition(content->reposition);
    Add__12StateMachineP5State(machine, (State *)content->fire);
    Init__17ExpatGondola_Fire(content->fire);
    Add__12StateMachineP5State(machine, (State *)&content->turnToTarget);
    Init__17BasicTurnToTargetPC23BasicTurnToTargetConfigP5State(&content->turnToTarget,
        ExpatShared_GetTurnToTargetConfig__Fv(), &content->idle);
    Add__12StateMachineP5State(machine, (State *)&content->chase);
    InitChase(&content->chase, G_ExpatShared_ChaseConfig, &content->navigate);
    Add__12StateMachineP5State(machine, (State *)&content->backAway);
    InitBackAway(&content->backAway, G_ExpatShared_BackAwayConfig, &content->navigate);
    Add__12StateMachineP5State(machine, (State *)&content->melee);
    InitMelee(&content->melee, G_ExpatShared_MeleeConfig, &content->backAway);
    Add__12StateMachineP5State(machine, (State *)&content->jump);
    InitJump(&content->jump);
    Add__12StateMachineP5State(machine, (State *)content->chargeShot);
    Init__23ExpatGondola_ChargeShot(content->chargeShot);
    Add__12StateMachineP5State(machine, (State *)content->knockback);
    Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(content->knockback,
        D_L11_002C5138, &content->navigate);
    Add__12StateMachineP5State(machine, (State *)&content->tangle);
    Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(&content->tangle, D_L11_002C5118,
        (State *)&content->hitMinor);
    machine->moby = self;
    Setup__12StateMachinePvi(machine, content->transient, D_L11_00284288.size);
    ExpatShared_CalcShirtType__FUiPUc(4, &self->shirt);
    GU_ClampToFloor__FP4VEC3fPfb(&self->pos, 0.2f, 0, 1);
    InitTransient(&content->link, self);
    AddTransient(&content->link, GetCollisionAttributes(self) | 0x10);
    content->unk_2D0 = 0;
    return 1;
}
