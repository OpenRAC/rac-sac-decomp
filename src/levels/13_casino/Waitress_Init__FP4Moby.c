/* Waitress_Init__FP4Moby -- 1260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks the waitress's patrol routes, enlarges the model, creates the tray,
 * registers with the enemy controller and the world grid and sets up the states.
 * The original copies the current scale into a local and overwrites it before
 * any read, and it tests the address of the route inside the parameters, which
 * is never null; both are kept.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct Moby Moby;
typedef struct Curve Curve;

typedef union AVec3 {
    u128 q;
    struct {
        float x;                /* 0x00 */
        float y;                /* 0x04 */
        float z;                /* 0x08 */
    } v;
} AVec3;

typedef struct ApeObj {
    char pad_00[0x90];
    AVec3 scale;                /* 0x90 */
    unsigned long long flags;   /* 0xA0, bit 34: scaled */
} ApeObj;

typedef struct SubObject {
    char pad_00[0xC5];
    unsigned char unk_C5;       /* 0xC5 */
} SubObject;

typedef struct Sub {
    SubObject *object;          /* 0x00 */
    char pad_04[0xAC];
    void (*postAnim)(Moby *moby);   /* 0xB0 */
} Sub;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;              /* 0x0C */
    int blocksPlayer;           /* 0x10 */
    int blocksCamera;           /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x43];
    unsigned char category;     /* 0x4B */
} MobyType;

struct Moby {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[3];
    Sub *sub;                   /* 0x48 */
    ApeObj *object;             /* 0x4C */
    char pad_50[4];
    struct WaitressParams *params;      /* 0x54 */
    struct WaitressContent *content;    /* 0x58 */
    char pad_5C[8];
    int flags;                  /* 0x64 */
};

typedef struct Navigate {
    char pad_00[0x34];
} Navigate;

/* The curves of the route and the places where drinks are served and refilled. */
typedef struct WaitressRoute {
    Curve *patrol;              /* 0x00 */
    int unk_04[2];              /* 0x04 */
    Curve *service[6];          /* 0x0C */
    void *tables[6];            /* 0x24 */
    void *refills[2];           /* 0x3C */
} WaitressRoute;

/* The placed parameters begin with the navigation data. */
typedef struct WaitressParams {
    Navigate navigate;          /* 0x00 */
    Moby *controller;           /* 0x34 */
    WaitressRoute route;        /* 0x38 */
} WaitressParams;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;      /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                       /* 0x0E */
    unsigned char grid;                       /* 0x0F */
    const Moby *owner;                        /* 0x10 */
    struct WorldGridTransientLink **previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct NavMeshUserData {
    char pad_00[3];
    unsigned char controllerIndex;  /* 0x03 */
} NavMeshUserData;

typedef struct SPRING_V4 {
    char pad_00[0x40];
} SPRING_V4;

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct WaitressContent {
    char pad_000[8];
    WorldGridTransientLink link;    /* 0x008 */
    NavMeshUserData navData;    /* 0x020 */
    SPRING_V4 spring;           /* 0x024 */
    Moby *tray;                 /* 0x064 */
    int drinks[3];              /* 0x068 */
    int drinkCount;             /* 0x074 */
    StateMachine machine;       /* 0x078 */
    char idle[0x14];            /* 0x08C */
    char patrol[0x30];          /* 0x0A0 */
    char refillTray[0x14];      /* 0x0D0 */
    char serve[0x14];           /* 0x0E4 */
    char goToTable[0x28];       /* 0x0F8 */
    int unk_120;                /* 0x120 */
    char transient[4];          /* 0x124 */
} WaitressContent;

extern const AVec3 _10AVec3Const$ONE;
extern const MATRIX4 g_identityMatrix;
extern WorldGrid G_dynaGrid[];
extern int D_L13_0025FA18;
extern const char D_L13_0029F980[];
extern const char D_L13_0029F9B0[];
extern const char D_L13_0029F9E0[];
extern const char D_L13_0029F9E8[];
extern const char D_L13_0029FA08[];
extern const char D_L13_0029FA20[];

extern WaitressContent *__15WaitressContent(WaitressContent *self);
extern void Dirty__6ApeObj(ApeObj *object);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, unsigned char mode);
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy, Navigate *navigate, float radius, float height);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(NavMeshUserData *data, VEC4 *pos);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate, Moby *moby, int type, void *data);
extern void Waitress_PostAnimCallback__FP4Moby(Moby *self);
extern void GAMEUTIL_InitSpring_V4__FP9SPRING_V4P4VEC4fff(SPRING_V4 *spring, VEC4 *value, float time, float damping, float limit);
extern void Init__18BasicActivatedIdlePC24BasicActivatedIdleConfigP5State(void *self, const void *config, void *next);
extern void Init__14WaitressPatrolPC17EnemyPatrolConfigP5CurveP8NavigatePC14NavigateParamsUi(void *self, const void *config, Curve *curve, Navigate *navigate, const void *params, unsigned int flags);
extern void Init__13BasicPlayAnimPC19BasicPlayAnimConfigP5State(void *self, const void *config, void *next);
extern void Init__19EnemyPatrolNavigatePC17EnemyPatrolConfigP5CurveP8NavigatePC14NavigateParamsUiP4Moby(void *self, const void *config, Curve *curve, Navigate *navigate, const void *params, unsigned int flags, Moby *moby);
extern void Add__12StateMachineP5State(StateMachine *machine, void *state);
extern void Setup__12StateMachinePvi(StateMachine *machine, void *data, int size);

/* Placement new: the constructor runs only for a non-null address. */
static __inline__ void Construct(WaitressContent *content)
{
    if (content != 0)
        __15WaitressContent(content);
}

static __inline__ void SetVec(AVec3 *a, float x, float y, float z)
{
    a->v.x = x;
    a->v.y = y;
    a->v.z = z;
}

/* A byte-sized truth value, like the C++ bool. */
typedef struct Bool8 { unsigned char value; } Bool8;

static __inline__ unsigned char IsNear(float a, float b, float epsilon)
{
    if (!(__builtin_fabsf(a - b) < epsilon))
        return 0;
    return 1;
}

static __inline__ unsigned char IsEqual(const AVec3 *a, const AVec3 *b, float epsilon)
{
    Bool8 equal;

    equal.value = 0;
    if (IsNear(a->v.x, b->v.x, epsilon) && IsNear(a->v.y, b->v.y, epsilon)
        && IsNear(a->v.z, b->v.z, epsilon))
        equal.value = 1;
    return equal.value;
}

static __inline__ void SetScale(ApeObj *object, const AVec3 *scale)
{
    unsigned long long scaled;

    object->scale.q = scale->q;
    scaled = !IsEqual(&object->scale, &_10AVec3Const$ONE, 0.00001f);
    object->flags = (object->flags & ~(1LL << 34)) | (scaled << 34);
    Dirty__6ApeObj(object);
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

static __inline__ void ClearDrinks(WaitressContent *content)
{
    int i;

    content->drinkCount = 0;
    for (i = 0; i < 3; i++)
        content->drinks[i] = 0;
}

static __inline__ void SetUnkC5(Moby *moby, int value)
{
    if (moby->sub != 0 && moby->sub->object != 0)
        moby->sub->object->unk_C5 = value;
}

int Waitress_Init__FP4Moby(Moby *self)
{
    WaitressContent *content = self->content;
    WaitressParams *params = self->params;
    StateMachine *machine;
    int i;
    int j;

    Construct(content);
    if (params->controller == 0)
        return 0;
    if (&params->route == 0)
        return 0;
    for (i = 0; i < 6; i++) {
        if (params->route.service[i] == 0)
            return 0;
        if (params->route.tables[i] == 0)
            return 0;
    }
    for (j = 0; j < 2; j++) {
        if (params->route.refills[j] == 0)
            return 0;
    }

    self->flags &= ~0x10;
    self->flags &= ~0x20;
    self->flags |= 0x400;
    if (self->object != 0) {
        {
            AVec3 scale;
            AVec3 value;

            scale.q = self->object->scale.q;
            SetVec(&value, 1.75f, 1.75f, 1.75f);
            scale.q = value.q;
            SetScale(self->object, &scale);
        }
    }

    content->tray = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x4DFA1BCB, 0x4DFA1BCB, &g_identityMatrix, 0);
    content->unk_120 = 0;
    content->navData.controllerIndex = EnemyController_Add__FP4MobyT0P8Navigateff(params->controller,
        self, &params->navigate, 0.5f, 0.5f);
    InitTransient(&content->link, self);
    AddTransient(&content->link, GetCollisionAttributes(self) | 0x1010);
    NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&content->navData, &self->pos);
    Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(&params->navigate, self, 1, &content->navData);
    self->sub->postAnim = Waitress_PostAnimCallback__FP4Moby;
    ClearDrinks(content);
    GAMEUTIL_InitSpring_V4__FP9SPRING_V4P4VEC4fff(&content->spring, 0, 0.05f, 0.4f, 100000.0f);

    Init__18BasicActivatedIdlePC24BasicActivatedIdleConfigP5State(content->idle, D_L13_0029F9E0, 0);
    Init__14WaitressPatrolPC17EnemyPatrolConfigP5CurveP8NavigatePC14NavigateParamsUi(content->patrol,
        D_L13_0029F9E8, params->route.patrol, &params->navigate, D_L13_0029F980, 0);
    Init__13BasicPlayAnimPC19BasicPlayAnimConfigP5State(content->serve, D_L13_0029FA08, content->goToTable);
    Init__19EnemyPatrolNavigatePC17EnemyPatrolConfigP5CurveP8NavigatePC14NavigateParamsUiP4Moby(
        content->goToTable, D_L13_0029FA20, params->route.service[0], &params->navigate, D_L13_0029F9B0, 0, 0);

    machine = &content->machine;
    machine->moby = self;
    Add__12StateMachineP5State(machine, content->goToTable);
    Add__12StateMachineP5State(machine, content->serve);
    Add__12StateMachineP5State(machine, content->refillTray);
    Add__12StateMachineP5State(machine, content->idle);
    Add__12StateMachineP5State(machine, content->patrol);
    Setup__12StateMachinePvi(machine, content->transient, D_L13_0025FA18);
    SetUnkC5(self, 1);
    return 1;
}
