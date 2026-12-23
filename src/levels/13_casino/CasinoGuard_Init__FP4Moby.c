/* CasinoGuard_Init__FP4Moby -- 1612 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a casino guard: its controllers, navigation, health, alert data, every
 * state of its state machine and its entry in the dynamic world grid.
 *
 * Adapted from rac-sac-decomp src/levels/13_casino/CasinoGuard_Respawn__FP4Moby.c.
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

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby Moby;

typedef struct Sub {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);   /* 0xB0 */
    void (*modifyJoints)(Moby *moby);   /* 0xB4 */
} Sub;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[8];
    unsigned int nameHash;          /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    unsigned char unk_47;           /* 0x47 */
    Sub *sub;                       /* 0x48 */
    char pad_4C[8];
    struct CasinoGuardParams *params;   /* 0x54 */
    struct CasinoGuardContent *content; /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;       /* 0x74 */
};

typedef struct Curve {
    int unk_00;                     /* 0x00 */
    VEC4 *points;                   /* 0x04 */
} Curve;

/* The navigation data comes first, the links of the guard follow it. */
typedef struct CasinoGuardParams {
    char pad_00[0x34];
    Moby *alertController;          /* 0x34 */
    Moby *controller;               /* 0x38 */
    char pad_3C[4];
    Curve *path;                    /* 0x40 */
    unsigned char unk_44;           /* 0x44 */
    unsigned char unk_45;           /* 0x45 */
    char pad_46[0xA];
    unsigned char useNavMesh;       /* 0x50 */
    char pad_51;
    unsigned char startsAlert;      /* 0x52 */
} CasinoGuardParams;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

/* A state that only needs its configuration. */
typedef struct ConfigState {
    State base;
    const void *config;             /* 0x0C */
} ConfigState;

typedef struct TargetState {
    State base;
    const void *config;             /* 0x0C */
    int unk_10;                     /* 0x10 */
} TargetState;

typedef struct AlertState {
    State base;
    const void *config;             /* 0x0C */
    struct AlertData *alert;        /* 0x10 */
    int unk_14;                     /* 0x14 */
} AlertState;

typedef struct TakedownState {
    State base;
    const void *config;             /* 0x0C */
    unsigned char *slot;            /* 0x10 */
    Moby *controller;               /* 0x14 */
    Moby *alertController;          /* 0x18 */
    struct AlertData *alert;        /* 0x1C */
    CasinoGuardParams *navigate;    /* 0x20 */
} TakedownState;

typedef struct AlertData {
    char pad_00[0x14];
} AlertData;

typedef struct CasinoGuardContent {
    float health;                   /* 0x000 */
    char pad_004[4];
    WorldGridTransientLink link;    /* 0x008 */
    int navUserData;                /* 0x020 */
    AlertData alert;                /* 0x024 */
    AlertData *alertData;           /* 0x038 */
    const void *alertConfig;        /* 0x03C */
    Moby *alertController;          /* 0x040 */
    char pad_044[0x10];
    unsigned char slot;             /* 0x054 */
    char pad_055[3];
    char spring[0x3C];              /* 0x058 */
    unsigned char unk_94;           /* 0x094 */
    char pad_095[3];
    MATRIX4 spawnMatrix;            /* 0x098 */
    unsigned char unk_D8;           /* 0x0D8 */
    unsigned char unk_D9;           /* 0x0D9 */
    char pad_0DA[2];
    int unk_DC;                     /* 0x0DC */
    unsigned char unk_E0;           /* 0x0E0 */
    char pad_0E1[3];
    StateMachine machine;           /* 0x0E4 */
    char activatedIdle[0x14];       /* 0x0F8 */
    char patrol[0x24];              /* 0x10C */
    TargetState unk_130;            /* 0x130 */
    TargetState unk_144;            /* 0x144 */
    ConfigState unk_158;            /* 0x158 */
    TakedownState takedown;         /* 0x168 */
    char tangle[0x14];              /* 0x18C */
    AlertState suspicious;          /* 0x1A0 */
    char playAnim[0x14];            /* 0x1B8 */
    State death;                    /* 0x1CC */
    ConfigState idle;               /* 0x1D8 */
    ConfigState unk_1E8;            /* 0x1E8 */
    ConfigState unk_1F8;            /* 0x1F8 */
    char pad_208[8];
    int unk_210;                    /* 0x210 */
    char transient[4];              /* 0x214 */
} CasinoGuardContent;

/* Shared size of the transient state data. */
typedef struct TransientSize {
    int size;
} TransientSize;

extern int G_levelId;
extern WorldGrid G_dynaGrid[];
extern TransientSize D_L13_0025E32C;
extern const char D_L13_0029CA68[];
extern const char D_L13_0029CA98[];
extern const char D_L13_0029CAC8[];
extern const char D_L13_0029CAF8[];
extern const char D_L13_0029CB00[];
extern const char D_L13_0029CB20[];
extern const char D_L13_0029CB40[];
extern const char D_L13_0029CB50[];
extern const char D_L13_0029CB60[];
extern const char D_L13_0029CB68[];
extern const char D_L13_0029CB78[];
extern const char D_L13_0029CB80[];
extern const char D_L13_0029CBB8[];
extern const char D_L13_0029CBD0[];
extern const char D_L13_0029CBE0[];
extern const char D_L13_0029CBF0[];

extern CasinoGuardContent *__18CasinoGuardContent(CasinoGuardContent *self);
extern void CasinoGuard_PostAnimCallback__FP4Moby(Moby *moby);
extern void CasinoGuard_ModifyJointsCallback__FP4Moby(Moby *moby);
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy,
    CasinoGuardParams *navigate, float radius, float height);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(void *data, VEC4 *pos);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(CasinoGuardParams *navigate,
    Moby *moby, int type, void *data);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern void GAMEUTIL_InitSpring_V4__FP9SPRING_V4P4VEC4fff(void *spring, VEC4 *value, float a,
    float b, float c);
extern void Init__13BasicPlayAnimPC19BasicPlayAnimConfigP5State(void *self, const void *config,
    State *next);
extern void Init__18BasicActivatedIdlePC24BasicActivatedIdleConfigP5State(void *self,
    const void *config, State *next);
extern void Init__19EnemyPatrolNavigatePC17EnemyPatrolConfigP5CurveP8NavigatePC14NavigateParamsUiP4Moby(
    void *self, const void *config, Curve *curve, CasinoGuardParams *navigate, const void *params,
    unsigned int flags, Moby *moby);
extern void Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(void *self, const void *config,
    State *next);
extern void Add__12StateMachineP5State(StateMachine *machine, State *state);
extern void Setup__12StateMachinePvi(StateMachine *machine, void *data, int size);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

/* Placement new: the constructor runs only for a non-null address. */
static __inline__ CasinoGuardContent *Construct(CasinoGuardContent *content)
{
    if (content != 0)
        __18CasinoGuardContent(content);
    return content;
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
    return GetFormAttributes(moby, ((unsigned int)moby->flags >> 3) & 1);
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

static __inline__ void CopyMatrix(MATRIX4 *to, const MATRIX4 *from)
{
    to->row[2].x = from->row[2].x;
    to->row[2].y = from->row[2].y;
    to->row[2].z = from->row[2].z;
    to->row[2].w = from->row[2].w;
    to->row[0].x = from->row[0].x;
    to->row[0].y = from->row[0].y;
    to->row[0].z = from->row[0].z;
    to->row[0].w = from->row[0].w;
    to->row[1].x = from->row[1].x;
    to->row[1].y = from->row[1].y;
    to->row[1].z = from->row[1].z;
    to->row[1].w = from->row[1].w;
    to->row[3].x = from->row[3].x;
    to->row[3].y = from->row[3].y;
    to->row[3].z = from->row[3].z;
    to->row[3].w = from->row[3].w;
}

/* Moves a position over a point of a path, keeping its height. */
static __inline__ void MoveOver(VEC4 *pos, const VEC4 *point)
{
    pos->x = point->x;
    pos->z = point->z;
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

static __inline__ void InitTakedown(TakedownState *state, const void *config, unsigned char *slot,
    Moby *controller, Moby *alertController, AlertData *alert, CasinoGuardParams *navigate)
{
    state->config = config;
    state->alertController = alertController;
    state->alert = alert;
    state->controller = controller;
    state->slot = slot;
    state->navigate = navigate;
}

static __inline__ void InitSuspicious(AlertState *state, const void *config, AlertData *alert)
{
    state->config = config;
    state->alert = alert;
    state->unk_14 = 0;
}

int CasinoGuard_Init__FP4Moby(Moby *self)
{
    CasinoGuardContent *content = self->content;
    CasinoGuardParams *params = self->params;
    StateMachine *machine;

    Construct(content);
    if (params->controller == 0)
        return 1;

    if (self->type->forms[self->form].nameHash == 0x27194C1)
        self->unk_47 = 1;
    self->flags &= ~0x10;
    self->flags &= ~0x20;
    self->flags &= ~0x400;
    self->flags |= 0x1000;
    content->slot = EnemyController_Add__FP4MobyT0P8Navigateff(params->controller, self, params,
        0.5f, 0.5f);
    if (params->path != 0)
        MoveOver(&self->matrix.row[3], params->path->points);
    GU_ClampToFloor__FP4VEC3fPfb(&self->matrix.row[3], 0.2f, 0, 1);
    NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&content->navUserData, &self->matrix.row[3]);
    if (params->useNavMesh)
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(params, self, 1,
            &content->navUserData);
    else
        Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(params, self, 0, 0);

    content->unk_D9 = 0;
    content->unk_DC = 0;
    content->unk_D8 = 0;
    content->unk_94 = 0;
    CopyMatrix(&content->spawnMatrix, &self->matrix);
    content->health = ENEMYSTATS_GetHealth__FUiUib(0x5C069615, G_levelId,
        GLOBALVARS_IsInReplayMode__Fv());
    GAMEUTIL_InitSpring_V4__FP9SPRING_V4P4VEC4fff(content->spring, 0, 0.05f, 0.4f, 100000.0f);
    content->unk_210 = 0;
    content->unk_E0 = 0;

    content->alertConfig = D_L13_0029CAC8;
    content->alertData = &content->alert;
    content->alertController = params->alertController;
    InitConfigState(&content->unk_1E8, D_L13_0029CBE0);
    InitConfigState(&content->idle, D_L13_0029CBD0);
    Init__13BasicPlayAnimPC19BasicPlayAnimConfigP5State(content->playAnim, D_L13_0029CBB8,
        &content->death);
    InitConfigState(&content->unk_1F8, D_L13_0029CBF0);
    Init__18BasicActivatedIdlePC24BasicActivatedIdleConfigP5State(content->activatedIdle,
        D_L13_0029CAF8, 0);
    if (params->path != 0) {
        if (params->startsAlert)
            Init__19EnemyPatrolNavigatePC17EnemyPatrolConfigP5CurveP8NavigatePC14NavigateParamsUiP4Moby(
                content->patrol, D_L13_0029CB20, params->path, params, D_L13_0029CA98, 0, 0);
        else
            Init__19EnemyPatrolNavigatePC17EnemyPatrolConfigP5CurveP8NavigatePC14NavigateParamsUiP4Moby(
                content->patrol, D_L13_0029CB00, params->path, params, D_L13_0029CA68, 0, 0);
        MoveOver(&self->matrix.row[3], params->path->points);
    }
    InitTargetState(&content->unk_130, D_L13_0029CB40, 0);
    InitTargetState(&content->unk_144, D_L13_0029CB50, 0);
    InitConfigState(&content->unk_158, D_L13_0029CB60);
    InitTakedown(&content->takedown, D_L13_0029CB68, &content->slot, params->controller,
        params->alertController, &content->alert, params);
    Init__14TangleVineTrapPC20TangleVineTrapConfigP5State(content->tangle, D_L13_0029CB78,
        &content->unk_144.base);
    InitSuspicious(&content->suspicious, D_L13_0029CB80, &content->alert);

    machine = &content->machine;
    machine->moby = self;
    Add__12StateMachineP5State(machine, &content->unk_1E8.base);
    Add__12StateMachineP5State(machine, &content->idle.base);
    Add__12StateMachineP5State(machine, (State *)content->playAnim);
    Add__12StateMachineP5State(machine, &content->death);
    Add__12StateMachineP5State(machine, &content->unk_1F8.base);
    Add__12StateMachineP5State(machine, (State *)content->activatedIdle);
    if (params->path != 0)
        Add__12StateMachineP5State(machine, (State *)content->patrol);
    Add__12StateMachineP5State(machine, &content->unk_130.base);
    Add__12StateMachineP5State(machine, &content->unk_144.base);
    Add__12StateMachineP5State(machine, &content->unk_158.base);
    Add__12StateMachineP5State(machine, &content->takedown.base);
    Add__12StateMachineP5State(machine, (State *)content->tangle);
    Add__12StateMachineP5State(machine, &content->suspicious.base);
    Setup__12StateMachinePvi(machine, content->transient, D_L13_0025E32C.size);

    InitTransient(&content->link, self);
    AddTransient(&content->link, GetCollisionAttributes(self) | 0x1010);
    self->sub->postAnim = CasinoGuard_PostAnimCallback__FP4Moby;
    self->sub->modifyJoints = CasinoGuard_ModifyJointsCallback__FP4Moby;
    if (params->unk_45 == 0)
        self->drawFlags = 8;
    if (params->unk_44 == 0)
        content->unk_94 = 1;
    return 1;
}
