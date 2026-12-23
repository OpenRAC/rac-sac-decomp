/* HenchbotGondola_Init__FP4Moby -- 952 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a gondola henchbot up: builds its content, registers and configures every
 * behaviour of its state machine, and enters it in the dynamic world grid.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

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

typedef struct Moby Moby;

typedef struct MobyAnimation {
    char pad_00[0xB0];
    void (*postCallback)(Moby *moby);   /* 0xB0 */
} MobyAnimation;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[3];
    MobyAnimation *animation;       /* 0x48 */
    char pad_4C[8];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short bangles;         /* 0x74 */
    char pad_76[2];
    unsigned int field_78;          /* 0x78 */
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

/* Common head of every behaviour of an enemy. */
typedef struct State {
    int f0;                         /* 0x00 */
    int f4;                         /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    State *previous;                /* 0x08 */
    void *owner;                    /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct Navigate {
    char pad_00[8];
    VEC2 target;                    /* 0x08 */
    char pad_10[0x24];
} Navigate;

typedef struct NavigateToPointConfig {
    char pad_00[4];
    const void *params;             /* 0x04 */
} NavigateToPointConfig;

typedef struct HenchbotGondolaContent {
    float health;                   /* 0x000 */
    const void *vtbl;               /* 0x004 */
    WorldGridTransientLink link;    /* 0x008 */
    int field_20;                   /* 0x020 */
    char pad_24[4];
    int field_28;                   /* 0x028 */
    StateMachine machine;           /* 0x02C */
    char pad_40[0x1C];
    Navigate navigate;              /* 0x05C */
    int field_90;                   /* 0x090 */
    int field_94;                   /* 0x094 */
    char pad_98[0x60];
    State idle;                     /* 0x0F8 */
    State goToTarget;               /* 0x104 */
    char pad_110[0x24];
    State turn;                     /* 0x134 */
    char pad_140[0x14];
    State chargeAttack;             /* 0x154 */
    State bite;                     /* 0x160 */
    char pad_16C[0xC];
    State waitOnGondola;            /* 0x178 */
    State onCarrier;                /* 0x184 */
    State gondolaJump;              /* 0x190 */
    State getHit;                   /* 0x19C */
    char pad_1A8[0xC];
    State getHitBig;                /* 0x1B4 */
    char pad_1C0[0xC];
    State knucklesKnockback;        /* 0x1CC */
    char pad_1D8[0x30];
    State stuck;                    /* 0x208 */
    char pad_214[0x10];
    State death;                    /* 0x224 */
    State tangleVineTrap;           /* 0x230 */
    char pad_23C[8];
    int effects;                    /* 0x244 */
    char transientData[4];          /* 0x248 */
} HenchbotGondolaContent;

/* Room the largest behaviour needs for its temporary data. */
typedef struct TransientSize {
    int bytes;                      /* 0x00 */
} TransientSize;

extern int G_levelId;
extern WorldGrid G_dynaGrid[];
extern const char D_L11_002C5710[];
extern const char D_L11_002C5728[];
extern const char D_L11_002C5740[];
extern const char D_L11_002C5708[];
extern const char D_L11_003C6230[];
extern const char D_L11_002C56D0[];
extern TransientSize D_L11_00284948;

extern void *memset(void *dst, int value, unsigned int size);
extern HenchbotGondolaContent *__22HenchbotGondolaContent(HenchbotGondolaContent *self);
extern void HenchbotGondola_PostAnimCallback__FP4Moby(Moby *moby);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern void HenchBotShared_SetupBangles__FPUs(unsigned short *bangles);
extern const NavigateToPointConfig *HenchbotShared_GetNavToConfigHop__Fv(void);
extern void Add__12StateMachineP5State(StateMachine *self, State *state);
extern void Setup__12StateMachinePvi(StateMachine *self, void *transientData, int size);
extern void Init__11BasicGetHitPC17BasicGetHitConfigP5State(State *self, const void *config,
                                                              State *next);
extern void Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(
    State *self, const void *config, Navigate *navigate);
extern void Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(State *self, const void *config,
                                                                  State *next);
extern void Init__18HenchbotGoToTargetPC24HenchbotGoToTargetConfigP8NavigateP5StateT3P4MobyUi(
    State *self, const void *config, Navigate *navigate, State *next, State *stuck, Moby *target,
    unsigned int flags);
extern void Init__10BasicMeleePC16BasicMeleeConfigP5StateP4VEC2(State *self, const void *config,
                                                                 State *next, VEC2 *target);
extern void Init__13HenchbotStuckP5StateP8NavigatePC14NavigateParamsUi(
    State *self, State *next, Navigate *navigate, const void *params, unsigned int flags);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    int attributes);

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
    link->owner = owner;
    link->kind = 2;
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

/* Builds the content in the memory of the moby. */
static __inline__ void ConstructContent(HenchbotGondolaContent *self)
{
    if (self != 0)
        __22HenchbotGondolaContent(self);
}

static __inline__ void SetMoby(StateMachine *self, Moby *moby)
{
    self->moby = moby;
}

int HenchbotGondola_Init__FP4Moby(Moby *self)
{
    HenchbotGondolaContent *content = self->state;

    ConstructContent(content);
    self->field_78 = (self->field_78 & 0xFFF0FFFF) | 0x20000;
    self->flags |= 0x41000;
    memset(&content->navigate, 0, sizeof(content->navigate));
    content->field_28 = 0;
    content->field_94 = 0;
    content->field_20 = 0;
    content->field_90 = 0xFF;
    content->health = ENEMYSTATS_GetHealth__FUiUib(0x9B68AAB9, G_levelId,
                                                   GLOBALVARS_IsInReplayMode__Fv());
    self->animation->postCallback = HenchbotGondola_PostAnimCallback__FP4Moby;

    Add__12StateMachineP5State(&content->machine, &content->getHit);
    Init__11BasicGetHitPC17BasicGetHitConfigP5State(&content->getHit, D_L11_002C5710,
                                                  &content->idle);
    Add__12StateMachineP5State(&content->machine, &content->getHitBig);
    Init__11BasicGetHitPC17BasicGetHitConfigP5State(&content->getHitBig, D_L11_002C5728,
                                                  &content->idle);
    Add__12StateMachineP5State(&content->machine, &content->death);
    Add__12StateMachineP5State(&content->machine, &content->knucklesKnockback);
    Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(
        &content->knucklesKnockback, D_L11_002C5740, &content->navigate);
    Add__12StateMachineP5State(&content->machine, &content->tangleVineTrap);
    Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(&content->tangleVineTrap, D_L11_002C5708,
                                                      &content->getHit);
    Add__12StateMachineP5State(&content->machine, &content->waitOnGondola);
    Add__12StateMachineP5State(&content->machine, &content->onCarrier);
    Add__12StateMachineP5State(&content->machine, &content->turn);
    Add__12StateMachineP5State(&content->machine, &content->gondolaJump);
    Add__12StateMachineP5State(&content->machine, &content->goToTarget);
    Init__18HenchbotGoToTargetPC24HenchbotGoToTargetConfigP8NavigateP5StateT3P4MobyUi(
        &content->goToTarget, D_L11_003C6230, &content->navigate, &content->turn, &content->stuck,
        0, 0);
    Add__12StateMachineP5State(&content->machine, &content->chargeAttack);
    Add__12StateMachineP5State(&content->machine, &content->bite);
    Init__10BasicMeleePC16BasicMeleeConfigP5StateP4VEC2(&content->bite, D_L11_002C56D0,
                                                     &content->idle, &content->navigate.target);
    Add__12StateMachineP5State(&content->machine, &content->stuck);
    Init__13HenchbotStuckP5StateP8NavigatePC14NavigateParamsUi(
        &content->stuck, &content->goToTarget, &content->navigate,
        HenchbotShared_GetNavToConfigHop__Fv()->params, 0);
    Add__12StateMachineP5State(&content->machine, &content->idle);
    SetMoby(&content->machine, self);
    Setup__12StateMachinePvi(&content->machine, content->transientData, D_L11_00284948.bytes);
    HenchBotShared_SetupBangles__FPUs(&self->bangles);

    InitTransient(&content->link, self);
    AddTransient(&content->link, GetCollisionAttributes(self) | 0x10);
    content->effects = 0;
    return 1;
}
