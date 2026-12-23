/* GadgetBot_Init__FP4Moby -- 1256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a gadget bot: enters it in the dynamic world grid, prepares its
 * navigation, fills the state machine of the bot and the one of the player
 * who controls it, and resets its health, positions and effects.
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

typedef struct AnimInfo {
    char pad_00[0xC5];
    unsigned char field_C5;         /* 0xC5 */
} AnimInfo;

typedef struct MobyAnim {
    AnimInfo *info;                 /* 0x00 */
    char pad_04[0xAC];
    void (*postAnim)(Moby *moby);   /* 0xB0 */
    void (*modifyJoints)(Moby *moby); /* 0xB4 */
} MobyAnim;

struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[8];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
};

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

/* The entry of a moving object in the world grid. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next; /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink *previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct NavMeshUserData {
    int field_00;                   /* 0x00 */
} NavMeshUserData;

typedef struct Navigate {
    char pad_00[0x31];
    unsigned char field_31;         /* 0x31 */
    char pad_32[2];
} Navigate;

typedef struct GadgetBotParams {
    Navigate navigate;              /* 0x00 */
    Moby *controller;               /* 0x34 */
    Moby *playerMoby;               /* 0x38 */
} GadgetBotParams;

typedef struct ControllerParams {
    char pad_00[4];
    unsigned int meshSignature;     /* 0x04 */
} ControllerParams;

typedef struct PLAYER PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    void *owner;                    /* 0x10 */
} StateMachine;

/* One behaviour of the bot. */
typedef struct State {
    int f0;                         /* 0x00 */
    int f4;                         /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct GadgetBotState {
    PLAYER *player;                 /* 0x000 */
    WorldGridTransientLink link;    /* 0x004 */
    NavMeshUserData navMesh;        /* 0x01C */
    int f20;                        /* 0x020 */
    StateMachine machine;           /* 0x024 */
    StateMachine playerMachine;     /* 0x038 */
    State wait;                     /* 0x04C */
    State attack;                   /* 0x058 */
    char pad_64[0x8];
    State fall;                     /* 0x06C */
    State inStack;                  /* 0x078 */
    State onStack;                  /* 0x084 */
    State follow;                   /* 0x090 */
    State aggressive;               /* 0x09C */
    State repair;                   /* 0x0A8 */
    State getHit;                   /* 0x0B4 */
    char pad_C0[0x4];
    State death;                    /* 0x0C4 */
    State holdLever;                /* 0x0D0 */
    State swing;                    /* 0x0DC */
    State shocked;                  /* 0x0E8 */
    State celebrate;                /* 0x0F4 */
    char pad_100[0x4];
    State inWheel;                  /* 0x104 */
    State exitWheel;                /* 0x110 */
    State playerOnGround;           /* 0x11C */
    State playerAttack;             /* 0x128 */
    char pad_134[0x8];
    State playerFall;               /* 0x13C */
    State playerGetOnStack;         /* 0x148 */
    State playerControlStack;       /* 0x154 */
    State playerGetHit;             /* 0x160 */
    char pad_16C[0x4];
    State playerDeath;              /* 0x170 */
    State playerCelebrate;          /* 0x17C */
    char pad_188[0x4];
    State playerRepair;             /* 0x18C */
    State playerWheel;              /* 0x198 */
    State playerBiteLever;          /* 0x1A4 */
    State playerSwing;              /* 0x1B0 */
    State playerShocked;            /* 0x1BC */
    State playerGetHelm;            /* 0x1C8 */
    State playerGoToScanner;        /* 0x1D4 */
    VEC3 position_1E0;              /* 0x1E0 */
    VEC3 position_1EC;              /* 0x1EC */
    VEC3 position_1F8;              /* 0x1F8 */
    int colorIndex;                 /* 0x204 */
    int enemyIndex;                 /* 0x208 */
    int targetId;                   /* 0x20C */
    float health;                   /* 0x210 */
    float shownHealth;              /* 0x214 */
    int healthBar;                  /* 0x218 */
    int field_21C;                  /* 0x21C */
    int field_220;                  /* 0x220 */
    int field_224;                  /* 0x224 */
    int field_228;                  /* 0x228 */
    int field_22C;                  /* 0x22C */
    char pad_230[0x78];
    char stateData[1];              /* 0x2A8, the memory of the states of both machines */
} GadgetBotState;

extern WorldGrid G_dynaGrid[];
extern int G_levelId;
extern int D_L04_00289A34;
extern int D_L04_00289A38;

extern GadgetBotState *__16GadgetBotContent(GadgetBotState *self);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC4 *min, VEC4 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid,
    WorldGridTransientLink *link, const VEC4 *min, const VEC4 *max, unsigned int attributes);
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(NavMeshUserData *data, VEC4 *pos);
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4Ui(NavMeshUserData *data, VEC4 *pos, unsigned int mesh);
extern Moby *GadgetBotController_GetInstance__Fv(void);
extern int NAVMESH_GetMeshIdFromSignature__FUi(unsigned int signature);
extern void Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate, Moby *moby, int type, void *data);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC4 *pos, int now);
extern PLAYER *DummyPlayer_GetPlayerFromMoby__FP4Moby(Moby *moby);
extern void Add__12StateMachineP5State(StateMachine *self, State *state);
extern void Setup__12StateMachinePvi(StateMachine *self, void *memory, int size);
extern void Splash_Init__Fv(void);
extern float GadgetBot_GetMaxHp__Fv(void);
extern void GadgetBot_ResetStackData__Fv(void);
extern void GadgetBot_PostAnimCallback__FP4Moby(Moby *moby);
extern void GadgetBot_ModifyJointsCallback__FP4Moby(Moby *moby);

static __inline__ void Copy(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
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
static __inline__ int SelectGrid(const VEC4 *min, const VEC4 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC4 *min,
                                       const VEC4 *max, unsigned int attributes, int grid)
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
    VEC4 min;
    VEC4 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

/* Constructs the state in the memory that the moby already owns. */
static __inline__ void ConstructState(GadgetBotState *state)
{
    if (state != 0)
        __16GadgetBotContent(state);
}

int GadgetBot_Init__FP4Moby(Moby *self)
{
    GadgetBotParams *params = self->params;
    GadgetBotState *state = self->state;
    StateMachine *machine;

    if (params->controller == 0 || params->playerMoby == 0)
        return 0;

    ConstructState(state);
    InitTransient(&state->link, self);
    AddTransient(&state->link, GetCollisionAttributes(self) | 0x1010);

    if (G_levelId == 15) {
        NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&state->navMesh, &self->pos);
    } else {
        ControllerParams *controller = GadgetBotController_GetInstance__Fv()->params;
        int mesh = NAVMESH_GetMeshIdFromSignature__FUi(controller->meshSignature);

        if (mesh == -1)
            NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&state->navMesh, &self->pos);
        else
            NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4Ui(&state->navMesh, &self->pos, mesh);
    }
    Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(&params->navigate, self, 1, &state->navMesh);
    params->navigate.field_31 = 3;
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(&params->navigate, &self->pos, 0);

    state->player = DummyPlayer_GetPlayerFromMoby__FP4Moby(params->playerMoby);
    state->f20 = 0;

    machine = &state->machine;
    machine->owner = self;
    Add__12StateMachineP5State(machine, &state->death);
    Add__12StateMachineP5State(machine, &state->getHit);
    Add__12StateMachineP5State(machine, &state->onStack);
    Add__12StateMachineP5State(machine, &state->inStack);
    Add__12StateMachineP5State(machine, &state->swing);
    Add__12StateMachineP5State(machine, &state->attack);
    Add__12StateMachineP5State(machine, &state->fall);
    Add__12StateMachineP5State(machine, &state->aggressive);
    Add__12StateMachineP5State(machine, &state->wait);
    Add__12StateMachineP5State(machine, &state->follow);
    Add__12StateMachineP5State(machine, &state->repair);
    Add__12StateMachineP5State(machine, &state->holdLever);
    Add__12StateMachineP5State(machine, &state->shocked);
    Add__12StateMachineP5State(machine, &state->celebrate);
    Add__12StateMachineP5State(machine, &state->inWheel);
    Add__12StateMachineP5State(machine, &state->exitWheel);
    Setup__12StateMachinePvi(machine, state->stateData, D_L04_00289A38);

    machine = &state->playerMachine;
    machine->owner = self;
    Add__12StateMachineP5State(machine, &state->playerGetHelm);
    Add__12StateMachineP5State(machine, &state->playerWheel);
    Add__12StateMachineP5State(machine, &state->playerDeath);
    Add__12StateMachineP5State(machine, &state->playerGetHit);
    Add__12StateMachineP5State(machine, &state->playerGetOnStack);
    Add__12StateMachineP5State(machine, &state->playerSwing);
    Add__12StateMachineP5State(machine, &state->playerAttack);
    Add__12StateMachineP5State(machine, &state->playerBiteLever);
    Add__12StateMachineP5State(machine, &state->playerFall);
    Add__12StateMachineP5State(machine, &state->playerOnGround);
    Add__12StateMachineP5State(machine, &state->playerControlStack);
    Add__12StateMachineP5State(machine, &state->playerRepair);
    Add__12StateMachineP5State(machine, &state->playerShocked);
    Add__12StateMachineP5State(machine, &state->playerCelebrate);
    Add__12StateMachineP5State(machine, &state->playerGoToScanner);
    Setup__12StateMachinePvi(machine, &state->stateData[D_L04_00289A38], D_L04_00289A34);

    Splash_Init__Fv();
    state->targetId = -1;
    state->enemyIndex = 0xFF;
    Copy(&state->position_1E0, &self->pos);
    Copy(&state->position_1EC, &self->pos);
    Copy(&state->position_1F8, &self->pos);
    state->colorIndex = self->mode;
    state->health = GadgetBot_GetMaxHp__Fv();
    state->shownHealth = state->health;
    state->field_21C = 0;
    state->field_22C = 0;
    state->field_228 = 0;
    state->field_224 = 0;
    state->field_220 = 0;
    state->healthBar = -1;
    GadgetBot_ResetStackData__Fv();

    self->anim->postAnim = GadgetBot_PostAnimCallback__FP4Moby;
    self->anim->modifyJoints = GadgetBot_ModifyJointsCallback__FP4Moby;
    self->color = 0xFFFFFFFF;
    self->flags |= 0x40000;
    if (self->anim != 0 && self->anim->info != 0)
        self->anim->info->field_C5 = 1;
    return 1;
}
