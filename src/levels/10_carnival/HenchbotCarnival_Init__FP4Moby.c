/* HenchbotCarnival_Init__FP4Moby -- 1132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a carnival henchbot: its navigation, health and target data, every
 * state of its state machine and its entry in the dynamic world grid.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Lvl01Tank_Init__FP4Moby.c.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct Moby Moby;

typedef struct Sub {
    char pad_00[0xB0];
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
    char pad_4C[4];
    char pad_50[4];
    struct HenchbotParams *params;    /* +0x54 */
    struct HenchbotCarnivalContent *content; /* +0x58 */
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
    Moby *unk_34;                     /* +0x34 */
    char pad_38[4];
    void *trigger;                    /* +0x3C */
    char pad_40[4];
    int jumpsDown;                    /* +0x44 */
    unsigned char useNavMesh;         /* +0x48 */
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

typedef struct AlertData {
    int unk_00;
    int unk_04;
    VEC2 pos;                         /* +0x08 */
    int alerted;                      /* +0x10 */
} AlertData;

typedef struct Hypnotized {
    State base;
    const void *config;               /* +0x0C */
    AlertData *data;                  /* +0x10 */
    int unk_14;
} Hypnotized;

typedef struct HenchbotCarnivalContent {
    float health;                     /* +0x000 */
    const void *vtbl;                 /* +0x004 */
    WorldGridTransientLink link;      /* +0x008 */
    char pad_020[0x1C];
    char navUserData[4];              /* +0x03C */
    AlertData alertData;              /* +0x040 */
    int unk_054;                      /* +0x054 */
    StateMachine machine;             /* +0x058 */
    State idle;                       /* +0x06C */
    State wait;                       /* +0x078 */
    State goToTarget;                 /* +0x084 */
    char pad_090[0x20];
    State turn;                       /* +0x0B0 */
    char pad_0BC[0x14];
    State chargeAttack;               /* +0x0D0 */
    State bite;                       /* +0x0DC */
    char pad_0E8[0xC];
    State jumpDown;                   /* +0x0F4 */
    State getHit;                     /* +0x100 */
    char pad_10C[0xC];
    State getHitBig;                  /* +0x118 */
    char pad_124[0xC];
    State knockback;                  /* +0x130 */
    char pad_13C[0x30];
    State stuck;                      /* +0x16C */
    char pad_178[0x10];
    State death;                      /* +0x188 */
    State trap;                       /* +0x194 */
    char pad_1A0[8];
    Hypnotized hypnotized;            /* +0x1A8 */
    int unk_1C0;                      /* +0x1C0 */
    char transient[4];                /* +0x1C4 */
} HenchbotCarnivalContent;

typedef struct GoToConfig {
    int unk_00;
    const void *params;               /* +0x04 */
} GoToConfig;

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
extern VEC3 g_zeroVec3;
extern TransientSize D_L10_0026DAB0;
extern const char D_L10_002AE5F8[];
extern const char D_L10_002AE630[];
extern const char D_L10_002AE638[];
extern const char D_L10_002AE650[];
extern const char D_L10_002AE668[];
extern const char D_L10_002AE680[];
extern const char D_L10_003AEC18[];
extern void HenchbotCarnival_PostAnimCallback__FP4Moby(Moby *moby);
extern void HenchBotShared_SetupBangles__FPUs(unsigned short *bangles);
extern const GoToConfig *HenchbotShared_GetNavToConfigHop__Fv(void);
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(void *data, VEC4 *pos);
extern void Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(State *self,
    const void *config, HenchbotParams *navigate);
extern void Init__11BasicGetHitPC17BasicGetHitConfigP5State(State *self, const void *config,
    State *next);
extern void Init__13HenchbotStuckP5StateP8NavigatePC14NavigateParamsUi(State *self, State *next,
    HenchbotParams *navigate, const void *params, unsigned int flags);
extern void Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(State *self, const void *config,
    State *next);
extern HenchbotCarnivalContent *__23HenchbotCarnivalContent(HenchbotCarnivalContent *self);

static __inline__ HenchbotCarnivalContent *Construct(HenchbotCarnivalContent *content)
{
    if (content != 0)
        __23HenchbotCarnivalContent(content);
    return content;
}

/* Takes the ground plane part of a position. */
static __inline__ void Flatten(VEC2 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->z;
}

static __inline__ void InitAlertData(AlertData *data, const VEC3 *pos)
{
    data->alerted = 0;
    Flatten(&data->pos, pos);
    data->unk_00 = 0;
    data->unk_04 = 0;
}

static __inline__ void InitHypnotized(Hypnotized *state, const void *config, AlertData *data)
{
    state->config = config;
    state->data = data;
    state->unk_14 = 0;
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

int HenchbotCarnival_Init__FP4Moby(Moby *self)
{
    HenchbotParams *params = self->params;
    HenchbotCarnivalContent *content = Construct(self->content);
    StateMachine *machine;

    if (params->unk_34 == 0)
        return 0;
    if (params->trigger == 0)
        return 0;

    self->unk_78_16 = 2;
    self->flags |= 0x1000;
    self->drawDistance = 30;
    self->updateDistance = 30;
    if (params->useNavMesh) {
        NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(content->navUserData, &self->pos);
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(params, self, 1,
            content->navUserData);
    } else {
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(params, self, 0, 0);
    }
    InitAlertData(&content->alertData, &g_zeroVec3);
    content->unk_054 = 0xFF;
    content->health = ENEMYSTATS_GetHealth__FUiUib(0xC1455728, G_levelId,
        GLOBALVARS_IsInReplayMode__Fv());
    self->sub->postAnim = HenchbotCarnival_PostAnimCallback__FP4Moby;

    machine = &content->machine;
    if (params->jumpsDown) {
        Add__12StateMachineP5State(machine, &content->wait);
        Add__12StateMachineP5State(machine, &content->jumpDown);
    }
    Add__12StateMachineP5State(machine, &content->getHit);
    Add__12StateMachineP5State(machine, &content->getHitBig);
    Add__12StateMachineP5State(machine, &content->death);
    Add__12StateMachineP5State(machine, &content->knockback);
    Init__17KnucklesKnockbackPC23KnucklesKnockbackConfigP8Navigate(&content->knockback,
        D_L10_002AE680, params);
    Add__12StateMachineP5State(machine, &content->trap);
    Add__12StateMachineP5State(machine, &content->hypnotized.base);
    Add__12StateMachineP5State(machine, &content->turn);
    Add__12StateMachineP5State(machine, &content->stuck);
    Add__12StateMachineP5State(machine, &content->goToTarget);
    Add__12StateMachineP5State(machine, &content->bite);
    Add__12StateMachineP5State(machine, &content->chargeAttack);
    Add__12StateMachineP5State(machine, &content->idle);

    Init__11BasicGetHitPC17BasicGetHitConfigP5State(&content->getHit, D_L10_002AE638,
        &content->idle);
    Init__11BasicGetHitPC17BasicGetHitConfigP5State(&content->getHitBig, D_L10_002AE650,
        &content->idle);
    Init__18HenchbotGoToTargetPC24HenchbotGoToTargetConfigP8NavigateP5StateT3P4MobyUi(
        &content->goToTarget, D_L10_003AEC18, params, &content->turn, &content->stuck, 0, 0);
    Init__13HenchbotStuckP5StateP8NavigatePC14NavigateParamsUi(&content->stuck,
        &content->goToTarget, params, HenchbotShared_GetNavToConfigHop__Fv()->params, 0);
    Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(&content->trap, D_L10_002AE630,
        &content->getHit);
    InitHypnotized(&content->hypnotized, D_L10_002AE668, 0);
    Init__10BasicMeleePC16BasicMeleeConfigP5StateP4VEC2(&content->bite, D_L10_002AE5F8,
        &content->idle, &params->unk_08);

    machine->moby = self;
    Setup__12StateMachinePvi(machine, content->transient, D_L10_0026DAB0.size);
    if (params->jumpsDown)
        SetActiveState__12StateMachineP5State(machine, &content->wait);
    else
        SetActiveState__12StateMachineP5State(machine, &content->idle);

    HenchBotShared_SetupBangles__FPUs(&self->drawFlags);
    InitTransient(&content->link, self);
    AddTransient(&content->link, GetCollisionAttributes(self) | 0x10);
    content->unk_1C0 = 0;
    return 1;
}
