/* Level05CasinoController_Init__FP4Moby -- 1052 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the casino controller: joins the enemy controller and the navigation
 * mesh, passes the continue point its target, builds the state machine and
 * registers the moby with the dynamic world grid.
 *
 * Adapted from rac-sac-decomp src/levels/22_graveyard/Level08Elevator_Init__FP4Moby.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float m[4][4];
} MATRIX4;

typedef struct {
    char pad_00[0xC];
    int unk_0C;               /* 0x0C */
    int unk_10;               /* 0x10 */
    int unk_14;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct {
    char pad_00[4];
    MobyForm *forms;          /* 0x04 */
    char pad_08[0x43];
    unsigned char unk_4B;     /* 0x4B */
} MobyType;

typedef struct Moby Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;      /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                       /* 0x0E */
    unsigned char grid;                       /* 0x0F */
    const Moby *owner;                        /* 0x10 */
    struct WorldGridTransientLink **previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    char pad_00[3];
    unsigned char controllerSlot;   /* 0x03 */
} NavMeshUserData;

typedef struct {
    char pad_00[0x3C];
} SPRING_V4;

typedef struct State {
    char pad_00[0xC];
    const void *config;             /* 0x0C */
    struct State *next;             /* 0x10 */
} State;

typedef struct {
    char pad_00[0x10];
    Moby *owner;                    /* 0x10 */
} StateMachine;

typedef struct {
    char pad_00[0x40];
} EnemyPatrolNavigate;

typedef struct {
    char pad_00[0xC];
    int unk_0C;                     /* 0x0C */
    char pad_10[4];
} PlayedState;

typedef struct {
    char pad_00[0x14];
    int unk_14;                     /* 0x14 */
    WorldGridTransientLink link;    /* 0x18 */
    NavMeshUserData navUserData;    /* 0x30 */
    SPRING_V4 spring;               /* 0x34 */
    StateMachine machine;           /* 0x70 */
    State idle;                     /* 0x84 */
    EnemyPatrolNavigate patrol;     /* 0x98 */
    State state_D8;                 /* 0xD8 */
    State state_EC;                 /* 0xEC */
    State playAnim;                 /* 0x100 */
    PlayedState state_114;          /* 0x114 */
    char transientData[1];          /* 0x128 */
} CasinoControllerContent;

typedef struct {
    char pad_00[0x34];
} Navigate;

typedef struct {
    Navigate navigate;              /* 0x00 */
    Moby *enemyController;          /* 0x34 */
    void *patrolCurve;              /* 0x38 */
    char pad_3C[0x28];
    int continueTarget1;            /* 0x64 */
    char pad_68[4];
    int continueTarget2;            /* 0x6C */
    int continueTarget3;            /* 0x70 */
    char pad_74[0x2C];
    Moby *linkedMoby;               /* 0xA0 */
} CasinoControllerParams;

typedef struct {
    char pad_00[0x25];
    unsigned char unk_25;           /* 0x25 */
} LinkedMobyParams;

typedef struct {
    int target;                     /* 0x00 */
} ContinuePointState;

typedef struct {
    char pad_00[0xB0];
    void (*postAnim)(Moby *);       /* 0xB0 */
    void (*modifyJoints)(Moby *);   /* 0xB4 */
} MobyAnim;

struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    unsigned char unk_47;           /* 0x47 */
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[8];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
};

typedef struct {
    int handle;                     /* 0x00 */
} TextureHandle;

typedef struct {
    unsigned int material;          /* 0x00 */
} MaterialHandle;

extern WorldGrid G_dynaGrid[];
extern const char D_L13_0029E180[];
extern const char D_L13_0029E1E0[];
extern const char D_L13_0029E1E8[];
extern const char D_L13_0029E208[];
extern const char D_L13_0029E218[];
extern const char D_L13_0029E228[];
extern int D_L13_0025F1D4;
extern TextureHandle D_L13_003168D4;
extern MaterialHandle g_gemGuard_exclaimation;
extern Moby *D_L13_0025F1CC;
extern unsigned char D_L13_0025F1D0;
extern unsigned char g_moby_firstInit;

extern CasinoControllerContent *__30Level05CasinoControllerContent(CasinoControllerContent *self);
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy, Navigate *navigate, float radius, float height);
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(NavMeshUserData *data, VEC4 *pos);
extern void Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate, Moby *moby, int type, void *data);
extern int LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(MATRIX4 *matrix, unsigned int *a, unsigned char *index);
extern Moby *ContinuePoint_GetLastCP__Fv(void);
extern void Init__13BasicPlayAnimPC19BasicPlayAnimConfigP5State(State *self, const void *config, void *next);
extern void Init__18BasicActivatedIdlePC24BasicActivatedIdleConfigP5State(State *self, const void *config, void *next);
extern void Init__19EnemyPatrolNavigatePC17EnemyPatrolConfigP5CurveP8NavigatePC14NavigateParamsUiP4Moby(EnemyPatrolNavigate *self, const void *config, void *curve, Navigate *navigate, const void *params, unsigned int flags, Moby *moby);
extern void Add__12StateMachineP5State(StateMachine *self, void *state);
extern void Setup__12StateMachinePvi(StateMachine *self, void *buffer, int size);
extern void GAMEUTIL_InitSpring_V4__FP9SPRING_V4P4VEC4fff(SPRING_V4 *spring, VEC4 *value, float a, float b, float c);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern void GemGuard_PostAnimCallback__FP4Moby(Moby *self);
extern void GemGuard_ModifyJointsCallback__FP4Moby(Moby *self);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);

static __inline__ void AddToGrid(WorldGridTransientLink *link, VEC3 *min, VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ int IsLarge(VEC3 *min, VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void InitLink(WorldGridTransientLink *link, Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

static __inline__ unsigned int GetGridAttributes(const Moby *self)
{
    MobyForm *form = &self->type->forms[self->form];
    unsigned int base = (self->flags & 0x1420) | 1;
    unsigned int attributes;
    int bit;

    attributes = form->unk_0C != 0 ? base | 0x80 : base;
    if (form->unk_10 != 0) {
        attributes |= 0x100;
    }
    if (form->unk_14 != 0) {
        attributes |= 0x200;
    }
    if (self->type->unk_4B == 1) {
        attributes |= 0x800;
    }
    bit = ((unsigned int)self->flags >> 3) & 1;
    if (bit != 0) {
        attributes |= 0x400;
    }
    return attributes;
}

static __inline__ void RegisterInGrid(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner)) {
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
    }
}

static __inline__ void SetOwner(StateMachine *machine, Moby *owner)
{
    machine->owner = owner;
}

static __inline__ CasinoControllerContent *ConstructContent(CasinoControllerContent *content)
{
    if (content != 0) {
        __30Level05CasinoControllerContent(content);
    }
    return content;
}

static __inline__ void InitState(State *state, const void *config, State *next)
{
    state->config = config;
    state->next = next;
}

int Level05CasinoController_Init__FP4Moby(Moby *self)
{
    CasinoControllerParams *params = self->params;
    CasinoControllerContent *content = self->state;
    MATRIX4 matrix;
    unsigned char index;

    ConstructContent(content);
    self->flags &= ~0x10;
    self->flags &= ~0x20;
    self->unk_47 = 1;
    self->flags &= ~0x400;
    self->flags |= 0x1000;
    content->navUserData.controllerSlot = EnemyController_Add__FP4MobyT0P8Navigateff(params->enemyController, self, &params->navigate, 0.5f, 0.5f);
    NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&content->navUserData, &self->pos);
    Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(&params->navigate, self, 0, 0);
    LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(&matrix, 0, &index);
    if (index == 1) {
        ((ContinuePointState *)ContinuePoint_GetLastCP__Fv()->state)->target = params->continueTarget1;
    } else if (index == 2) {
        ((ContinuePointState *)ContinuePoint_GetLastCP__Fv()->state)->target = params->continueTarget2;
    } else if (index == 3) {
        ((ContinuePointState *)ContinuePoint_GetLastCP__Fv()->state)->target = params->continueTarget3;
    }

    InitState(&content->state_D8, D_L13_0029E208, 0);
    InitState(&content->state_EC, D_L13_0029E218, 0);
    Init__13BasicPlayAnimPC19BasicPlayAnimConfigP5State(&content->playAnim, D_L13_0029E228, &content->state_114);
    Init__18BasicActivatedIdlePC24BasicActivatedIdleConfigP5State(&content->idle, D_L13_0029E1E0, 0);
    Init__19EnemyPatrolNavigatePC17EnemyPatrolConfigP5CurveP8NavigatePC14NavigateParamsUiP4Moby(&content->patrol, D_L13_0029E1E8, params->patrolCurve, &params->navigate, D_L13_0029E180, 0, 0);

    SetOwner(&content->machine, self);
    Add__12StateMachineP5State(&content->machine, &content->playAnim);
    Add__12StateMachineP5State(&content->machine, &content->state_114);
    Add__12StateMachineP5State(&content->machine, &content->idle);
    Add__12StateMachineP5State(&content->machine, &content->patrol);
    Add__12StateMachineP5State(&content->machine, &content->state_EC);
    Add__12StateMachineP5State(&content->machine, &content->state_D8);
    Setup__12StateMachinePvi(&content->machine, content->transientData, D_L13_0025F1D4);

    GAMEUTIL_InitSpring_V4__FP9SPRING_V4P4VEC4fff(&content->spring, 0, 0.05f, 0.4f, 100000.0f);
    content->state_114.unk_0C = 0;
    content->unk_14 = 0;
    ((LinkedMobyParams *)params->linkedMoby->params)->unk_25 = 0;
    InitLink(&content->link, self);
    RegisterInGrid(&content->link, GetGridAttributes(self) | 0x1010);

    self->anim->postAnim = GemGuard_PostAnimCallback__FP4Moby;
    self->anim->modifyJoints = GemGuard_ModifyJointsCallback__FP4Moby;
    g_gemGuard_exclaimation.material = DRAW_SetMaterialTexHandle__FUii(g_gemGuard_exclaimation.material, D_L13_003168D4.handle);
    D_L13_0025F1CC = self;
    self->phase = 0;
    HUDHELP_ForgetHelpWasShown__Fi(-0xE6);
    HUDHELP_ForgetHelpWasShown__Fi(-0xE7);
    HUDHELP_ForgetHelpWasShown__Fi(-0x24);
    D_L13_0025F1D0 = g_moby_firstInit;
    return 1;
}
