/* HenchbotHighStakes_Init__FP4Moby -- 864 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a high stakes henchbot up: builds its content, registers and configures
 * every behaviour of its state machine, and prepares its world grid entry.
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

typedef struct Navigate {
    char pad_00[8];
    VEC2 target;                    /* 0x08 */
    char pad_10[0x24];
} Navigate;

typedef struct Curve Curve;

typedef struct HenchbotParams {
    Navigate navigate;              /* 0x00 */
    char pad_34[8];
    Curve *path;                    /* 0x3C */
    unsigned char followsPath;      /* 0x40 */
    char pad_41[0x13];
    unsigned char startsOnPath;     /* 0x54 */
} HenchbotParams;

typedef struct IdleState {
    State base;                     /* 0x00 */
    const void *config;             /* 0x0C */
} IdleState;

typedef struct HenchbotHighStakesContent {
    float health;                   /* 0x000 */
    const void *vtbl;               /* 0x004 */
    WorldGridTransientLink link;    /* 0x008 */
    char pad_20[0x30];
    unsigned char field_50;         /* 0x050 */
    char pad_51[3];
    int field_54;                   /* 0x054 */
    int field_58;                   /* 0x058 */
    char pad_5C[4];
    float field_60;                 /* 0x060 */
    char pad_64[4];
    StateMachine machine;           /* 0x068 */
    IdleState idle;                 /* 0x07C */
    State goToTarget;               /* 0x08C */
    char pad_98[0x20];
    State navigateToPoint;          /* 0x0B8 */
    char pad_C4[0x14];
    State bite;                     /* 0x0D8 */
    char pad_E4[0xC];
    State field_F0;                 /* 0x0F0 */
    State startPath;                /* 0x0FC */
    char pad_108[0x38];
    State followPath;               /* 0x140 */
    char pad_14C[0x38];
    State biteClank;                /* 0x184 */
    char pad_190[8];
    State getHit;                   /* 0x198 */
    char pad_1A4[0xC];
    State getHitBig;                /* 0x1B0 */
    char pad_1BC[0xC];
    State stuck;                    /* 0x1C8 */
    char pad_1D4[0x10];
    State arenaEnter;               /* 0x1E4 */
    char pad_1F0[0x20];
    int effects;                    /* 0x210 */
    char transientData[4];          /* 0x214 */
} HenchbotHighStakesContent;

/* Room the largest behaviour needs for its temporary data. */
typedef struct TransientSize {
    int bytes;                      /* 0x00 */
} TransientSize;

extern int G_levelId;
extern const char _vt$25HenchbotHighStakesContent[];
extern const char D_L15_00397738[];
extern const char D_L15_00259770[];
extern const char D_L15_00298300[];
extern const char D_L15_00397750[];
extern char g_HenchbotHS_biteclankConfig[];
extern TransientSize D_L15_00259724;

extern void func_L15_0E8028(StateMachine *machine);
extern void HenchbotHS_PostAnimCallback__FP4Moby(Moby *moby);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern void HenchBotShared_SetupBangles__FPUs(unsigned short *bangles);
extern void Add__12StateMachineP5State(StateMachine *self, State *state);
extern void Setup__12StateMachinePvi(StateMachine *self, void *transientData, int size);
extern void Init__17ArenaGBEnterTablePC18ArenaGBEnterConfigP8NavigateP5State(
    State *self, const void *config, Navigate *navigate, State *next);
extern const void *HenchbotShared_GetGetHitConfig__Fv(void);
extern const void *HenchbotShared_GetGetHitBigConfig__Fv(void);
extern const void *HenchbotShared_GetChargeRunNavParams__Fv(void);
extern const void *HenchbotShared_GetNavToConfigWalk__Fv(void);
extern const void *HenchbotShared_GetBiteAttackConfig__Fv(void);
extern const void *HenchbotShared_GetWalkNavParams__Fv(void);
extern void Init__11BasicGetHitPC17BasicGetHitConfigP5State(State *self, const void *config,
                                                              State *next);
extern void Init__13HenchbotStuckP5StateP8NavigatePC14NavigateParamsUi(
    State *self, State *next, Navigate *navigate, const void *params, unsigned int flags);
extern void Init__18HenchbotGoToTargetPC24HenchbotGoToTargetConfigP8NavigateP5StateT3P4MobyUi(
    State *self, const void *config, Navigate *navigate, State *next, State *stuck, Moby *target,
    unsigned int flags);
extern void Init__20BasicNavigateToPointPC26BasicNavigateToPointConfigP8NavigateP5StateT314GoToPointFlags(
    State *self, const void *config, Navigate *navigate, State *next, State *stuck, int flags);
extern void Init__10BasicMeleePC16BasicMeleeConfigP5StateP4VEC2(State *self, const void *config,
                                                                 State *next, VEC2 *target);
extern void Init__28HenchbotHighStakes_BiteClankP34HenchbotHighStakes_BiteClankConfigP5State(
    State *self, void *config, State *next);
extern void Init__18HenchbotFollowPathPC17EnemyPatrolConfigPC24HenchbotGoToTargetConfigP5CurveP5StateP8NavigatePC14NavigateParamsUi(
    State *self, const void *patrol, const void *goToTarget, Curve *path, State *next,
    Navigate *navigate, const void *params, unsigned int flags);

/* Builds the content in the memory of the moby. */
static __inline__ void ConstructContent(HenchbotHighStakesContent *self)
{
    if (self != 0) {
        self->vtbl = _vt$25HenchbotHighStakesContent;
        func_L15_0E8028(&self->machine);
        self->effects = 0;
    }
}

static __inline__ void SetMoby(StateMachine *self, Moby *moby)
{
    self->moby = moby;
}

static __inline__ void InitIdle(IdleState *self, const void *config)
{
    self->config = config;
}

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->owner = owner;
    link->kind = 2;
    link->previous = 0;
    link->next = 0;
}

int HenchbotHighStakes_Init__FP4Moby(Moby *self)
{
    HenchbotHighStakesContent *content = self->state;
    HenchbotParams *params = self->params;

    ConstructContent(content);
    self->animation->postCallback = HenchbotHS_PostAnimCallback__FP4Moby;
    content->field_54 = 0;
    content->field_50 = 0;
    content->field_58 = 0;
    content->field_60 = -99.99f;
    content->health = ENEMYSTATS_GetHealth__FUiUib(0x5F9635CB, G_levelId,
                                                   GLOBALVARS_IsInReplayMode__Fv());
    HenchBotShared_SetupBangles__FPUs(&self->bangles);

    Add__12StateMachineP5State(&content->machine, &content->arenaEnter);
    Add__12StateMachineP5State(&content->machine, &content->idle.base);
    Add__12StateMachineP5State(&content->machine, &content->field_F0);
    Add__12StateMachineP5State(&content->machine, &content->getHit);
    Add__12StateMachineP5State(&content->machine, &content->getHitBig);
    Add__12StateMachineP5State(&content->machine, &content->stuck);
    Add__12StateMachineP5State(&content->machine, &content->goToTarget);
    Add__12StateMachineP5State(&content->machine, &content->navigateToPoint);
    Add__12StateMachineP5State(&content->machine, &content->bite);
    Add__12StateMachineP5State(&content->machine, &content->followPath);
    Add__12StateMachineP5State(&content->machine, &content->startPath);
    Add__12StateMachineP5State(&content->machine, &content->biteClank);

    Init__17ArenaGBEnterTablePC18ArenaGBEnterConfigP8NavigateP5State(
        &content->arenaEnter, D_L15_00397738, &params->navigate, &content->idle.base);
    InitIdle(&content->idle, D_L15_00259770);
    Init__11BasicGetHitPC17BasicGetHitConfigP5State(
        &content->getHit, HenchbotShared_GetGetHitConfig__Fv(), &content->idle.base);
    Init__11BasicGetHitPC17BasicGetHitConfigP5State(
        &content->getHitBig, HenchbotShared_GetGetHitBigConfig__Fv(), &content->idle.base);
    Init__13HenchbotStuckP5StateP8NavigatePC14NavigateParamsUi(
        &content->stuck, &content->idle.base, &params->navigate,
        HenchbotShared_GetChargeRunNavParams__Fv(), 0);
    Init__18HenchbotGoToTargetPC24HenchbotGoToTargetConfigP8NavigateP5StateT3P4MobyUi(
        &content->goToTarget, D_L15_00298300, &params->navigate, 0, &content->stuck, 0, 0);
    Init__20BasicNavigateToPointPC26BasicNavigateToPointConfigP8NavigateP5StateT314GoToPointFlags(
        &content->navigateToPoint, HenchbotShared_GetNavToConfigWalk__Fv(), &params->navigate, 0,
        &content->stuck, 0);
    Init__10BasicMeleePC16BasicMeleeConfigP5StateP4VEC2(
        &content->bite, HenchbotShared_GetBiteAttackConfig__Fv(), &content->idle.base,
        &params->navigate.target);
    Init__28HenchbotHighStakes_BiteClankP34HenchbotHighStakes_BiteClankConfigP5State(
        &content->biteClank, g_HenchbotHS_biteclankConfig, &content->startPath);

    if (params->startsOnPath) {
        Init__18HenchbotFollowPathPC17EnemyPatrolConfigPC24HenchbotGoToTargetConfigP5CurveP5StateP8NavigatePC14NavigateParamsUi(
            &content->startPath, D_L15_00397750, D_L15_00298300, params->path,
            &content->idle.base, &params->navigate, HenchbotShared_GetWalkNavParams__Fv(), 0);
    } else if (params->followsPath) {
        Init__18HenchbotFollowPathPC17EnemyPatrolConfigPC24HenchbotGoToTargetConfigP5CurveP5StateP8NavigatePC14NavigateParamsUi(
            &content->followPath, D_L15_00397750, D_L15_00298300, params->path,
            &content->idle.base, &params->navigate, HenchbotShared_GetWalkNavParams__Fv(), 0);
    }

    SetMoby(&content->machine, self);
    Setup__12StateMachinePvi(&content->machine, content->transientData, D_L15_00259724.bytes);
    InitTransient(&content->link, self);
    content->effects = 0;
    self->flags |= 0x30;
    return 1;
}
