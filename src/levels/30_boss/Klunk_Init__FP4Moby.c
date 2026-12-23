/* Klunk_Init__FP4Moby -- 880 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets Klunk up for the final fight: builds his states and starts the intro,
 * enters him in the world grid and shows the boss health bar.
 */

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

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnimCallback)(struct Moby *moby);        /* 0xB0 */
    void (*modifyJointsCallback)(struct Moby *moby);    /* 0xB4 */
} MobyAnim;

typedef struct ApeObj {
    char pad_000[0x130];
    unsigned long long renderFlags; /* 0x130 */
} ApeObj;

typedef struct Navigate {
    char pad_00[0x34];
    struct Moby *controller;        /* 0x34 */
} Navigate;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const struct Moby *owner;       /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

/* One behaviour of its owner; every kind of state has its own vtable. */
typedef struct State {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct StateMachine {
    char pad_00[0x10];
    struct Moby *moby;              /* 0x10 */
    int unk_14;                     /* 0x14 */
} StateMachine;

typedef struct KlunkStates {
    State mounted;                  /* 0x00 */
    State jumpToSuit;               /* 0x0C */
    State takeDownAttempt;          /* 0x18 */
    State takeDownSuccess;          /* 0x24 */
    State takeDownFail;             /* 0x30 */
    State takeDownClankFail;        /* 0x3C */
    State fightIntro;               /* 0x48 */
    State suitDeactivateScene;      /* 0x54 */
    StateMachine machine;           /* 0x60 */
} KlunkStates;

typedef struct KlunkContent {
    float health;                   /* 0x00 */
    const void *vtbl;               /* 0x04 */
    KlunkStates states;             /* 0x08 */
    float glowPhase;                /* 0x80 */
    int enemyIndex;                 /* 0x84 */
    WorldGridTransientLink link;    /* 0x88 */
    int unk_A0;                     /* 0xA0 */
    unsigned char unk_A4;           /* 0xA4 */
    unsigned char unk_A5;           /* 0xA5 */
    unsigned char unk_A6;           /* 0xA6 */
    char pad_A7;
    char transientData[4];          /* 0xA8 */
} KlunkContent;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47;
    MobyAnim *anim;                 /* 0x48 */
    ApeObj *object;                 /* 0x4C */
    char pad_50[4];
    Navigate *params;               /* 0x54 */
    KlunkContent *state;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct SkillPointTempData {
    char pad_00[8];
    unsigned char unk_08;           /* 0x08 */
    char pad_09[3];
    unsigned char unk_0C;           /* 0x0C */
} SkillPointTempData;

typedef struct PLAYER PLAYER;
typedef struct GDE_AnimEvent GDE_AnimEvent;

extern const char _vt$12EnemyContent[];
extern WorldGrid G_dynaGrid[];
extern int G_levelId;
extern int D_L30_0025D8AC;
extern PLAYER *g_pActivePlayer;
extern SkillPointTempData g_skillPointTempData;

extern KlunkStates *__Q212KlunkContent5State(KlunkStates *self);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate,
                                                                      Moby *moby, int type,
                                                                      void *data);
extern void Add__12StateMachineP5State(StateMachine *self, State *state);
extern void Setup__12StateMachinePvi(StateMachine *self, void *data, int size);
extern void SetActiveState__12StateMachineP5State(StateMachine *self, State *state);
extern unsigned char Klunk_AnimEventCB__FP4MobyP13GDE_AnimEvent(Moby *moby, GDE_AnimEvent *event);
extern void CLANK_RegisterSpecialAnimEventCallback__FP5CLANKPFP4MobyP13GDE_AnimEvent_b(
    PLAYER *clank, unsigned char (*callback)(Moby *moby, GDE_AnimEvent *event));
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern void Klunk_ModifyJointsCallback__FP4Moby(Moby *moby);
extern void Klunk_PostAnimCallback__FP4Moby(Moby *moby);
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy,
                                                      Navigate *navigate, float radius,
                                                      float height);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDBOSSBAR_Init__Fv(void);
extern void HUDBOSSBAR_InitBar__Fb(int second);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);

/* Constructs the content in the memory the moby already owns. */
static __inline__ void ConstructContent(KlunkContent *self)
{
    if (self != 0) {
        self->vtbl = _vt$12EnemyContent;
        __Q212KlunkContent5State(&self->states);
        self->unk_A0 = 0;
    }
}

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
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

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

int Klunk_Init__FP4Moby(Moby *self)
{
    Navigate *navigate = self->params;
    KlunkContent *content = self->state;
    StateMachine *machine;

    ConstructContent(content);
    if (navigate->controller == 0
        || !Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(navigate, self, 0, 0))
        return 0;
    ConstructContent(content);

    machine = &content->states.machine;
    machine->moby = self;
    Add__12StateMachineP5State(machine, &content->states.mounted);
    Add__12StateMachineP5State(machine, &content->states.jumpToSuit);
    Add__12StateMachineP5State(machine, &content->states.takeDownAttempt);
    Add__12StateMachineP5State(machine, &content->states.takeDownSuccess);
    Add__12StateMachineP5State(machine, &content->states.takeDownFail);
    Add__12StateMachineP5State(machine, &content->states.takeDownClankFail);
    Add__12StateMachineP5State(machine, &content->states.fightIntro);
    Add__12StateMachineP5State(machine, &content->states.suitDeactivateScene);
    Setup__12StateMachinePvi(machine, content->transientData, D_L30_0025D8AC);
    content->unk_A5 = 0;
    content->unk_A6 = 1;
    CLANK_RegisterSpecialAnimEventCallback__FP5CLANKPFP4MobyP13GDE_AnimEvent_b(
        g_pActivePlayer, Klunk_AnimEventCB__FP4MobyP13GDE_AnimEvent);
    SetActiveState__12StateMachineP5State(machine, &content->states.fightIntro);
    content->health = ENEMYSTATS_GetHealth__FUiUib(0xDD406F08, G_levelId,
                                                   GLOBALVARS_IsInReplayMode__Fv());

    InitTransient(&content->link, self);
    AddTransient(&content->link, GetCollisionAttributes(self) | 0x10);
    self->anim->modifyJointsCallback = Klunk_ModifyJointsCallback__FP4Moby;
    self->anim->postAnimCallback = Klunk_PostAnimCallback__FP4Moby;
    content->enemyIndex = EnemyController_Add__FP4MobyT0P8Navigateff(navigate->controller, self,
                                                                     navigate, 0.6f, 0.6f);
    content->glowPhase = 0.0f;
    content->unk_A4 = 0;
    HUDHELP_ForgetHelpWasShown__Fi(-0x1D1);
    HUDBOSSBAR_Init__Fv();
    HUDBOSSBAR_InitBar__Fb(0);
    self->phase = 0;
    self->flags |= 0x40000;
    if (!GLOBAL_GetFlagBit__FUiUc(0x1F, 7)) {
        g_skillPointTempData.unk_0C = 1;
        g_skillPointTempData.unk_08 = 0;
    }
    content->unk_A0 = 0;
    if (self->object != 0)
        self->object->renderFlags &= ~(1LL << 49);
    return 1;
}
