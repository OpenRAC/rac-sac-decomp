/* Arena5Guard_Init__FP4Moby -- 552 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets an arena guard up: builds its behaviour data, enters it in the dynamic world
 * grid and, when its navigation data is usable, starts its idle and chase states.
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

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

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

typedef struct Navigate Navigate;
typedef struct ArenaPursueConfig ArenaPursueConfig;

/* One behaviour of a guard; every kind of state has its own vtable. */
typedef struct State {
    int field_00;                   /* 0x00 */
    int field_04;                   /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct StateMachine {
    char data[0x8C];
} StateMachine;

typedef struct GuardContent {
    int field_00;                   /* 0x00 */
    const void *vtbl;               /* 0x04 */
    WorldGridTransientLink link;    /* 0x08 */
    State idle;                     /* 0x20 */
    char pad_2C[4];
    State chase;                    /* 0x30 */
    char pad_3C[0xC];
    StateMachine machine;           /* 0x48 */
    char transientData[1];          /* 0xD4 */
} GuardContent;

extern const char _vt$5State[];
extern const char _vt$18Arena5GuardContent[];
extern const char _vt$11A5GuardIdle[];
extern const char _vt$12A5GuardChase[];
extern const ArenaPursueConfig D_L25_002997D8;
extern int D_L25_002997F0;

extern StateMachine *__12StateMachine(StateMachine *self);
extern void Add__12StateMachineP5State(StateMachine *self, State *state);
extern void Setup__12StateMachinePvi(StateMachine *self, void *data, int size);
extern void Init__17ArenaStateMachineP4Moby(StateMachine *self, Moby *moby);
extern void Init__11ArenaPursuePC17ArenaPursueConfigP8Navigateb(
    State *self, const ArenaPursueConfig *config, Navigate *navigate, int flag);
extern void Navigate_FixLinks__FP8Navigate(Navigate *navigate);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(
    Navigate *navigate, Moby *moby, int type, void *data);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->field_00 = 0;
    self->field_04 = 0;
    self->vtbl = vtbl;
}

static __inline__ GuardContent *ConstructContent(GuardContent *self)
{
    if (self != 0) {
        self->vtbl = _vt$18Arena5GuardContent;
        InitState(&self->idle, _vt$11A5GuardIdle);
        InitState(&self->chase, _vt$12A5GuardChase);
        __12StateMachine(&self->machine);
    }
    return self;
}

int Arena5Guard_Init__FP4Moby(Moby *self)
{
    Navigate *navigate = self->params;
    GuardContent *content = ConstructContent(self->state);

    InitTransient(&content->link, self);
    AddTransient(&content->link, GetCollisionAttributes(self) | 0x10);
    Navigate_FixLinks__FP8Navigate(navigate);
    if (!Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(navigate, self, 0, 0))
        return 0;
    Add__12StateMachineP5State(&content->machine, &content->idle);
    Add__12StateMachineP5State(&content->machine, &content->chase);
    Init__11ArenaPursuePC17ArenaPursueConfigP8Navigateb(&content->chase, &D_L25_002997D8,
                                                        navigate, 1);
    Init__17ArenaStateMachineP4Moby(&content->machine, self);
    Setup__12StateMachinePvi(&content->machine, content->transientData, D_L25_002997F0);
    return 1;
}
