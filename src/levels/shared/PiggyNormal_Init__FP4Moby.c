/* PiggyNormal_Init__FP4Moby -- 716 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a pig: registers the states of its state machine, puts it on the floor and enters
 * it in the dynamic world grid. The original clears the head of the effect list twice, in
 * the constructor and again after the state machine is set up.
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

struct Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const struct Moby *owner;       /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

/* One behaviour of the pig; every kind of state derives from it. */
typedef struct State {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    const void *vtbl;               /* 0x08 */
    int unk_0C;                     /* 0x0C */
} State;

typedef struct StateMachine {
    char pad_00[0x8C];
} StateMachine;

typedef struct ArenaIdle {
    State base;                     /* 0x00 */
    const void *config;             /* 0x10 */
} ArenaIdle;

typedef struct ArenaPlayAnim {
    State base;                     /* 0x00 */
    const void *config;             /* 0x10 */
} ArenaPlayAnim;

typedef struct EffectCallbackManager {
    void *head;                     /* 0x00 */
} EffectCallbackManager;

typedef struct PiggyNormalContent {
    float health;                   /* 0x000 */
    const void *vtbl;               /* 0x004 */
    WorldGridTransientLink link;    /* 0x008 */
    char navCollision[0x44];        /* 0x020 */
    struct Moby *parent;            /* 0x064 */
    int unk_68;                     /* 0x068 */
    int noSparkles;                 /* 0x06C */
    unsigned char disguise;         /* 0x070 */
    unsigned char changedModel;     /* 0x071 */
    unsigned char enlarged;         /* 0x072 */
    unsigned char unk_73;           /* 0x073 */
    StateMachine machine;           /* 0x074 */
    ArenaIdle idle;                 /* 0x100 */
    ArenaPlayAnim playAnim;         /* 0x114 */
    ArenaPlayAnim enter;            /* 0x128 */
    ArenaPlayAnim leave;            /* 0x13C */
    State explode;                  /* 0x150 */
    State revert;                   /* 0x160 */
    State chase;                    /* 0x170 */
    State wander;                   /* 0x180 */
    EffectCallbackManager effects;  /* 0x190 */
    char transientData[4];          /* 0x194 */
} PiggyNormalContent;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[8];
    unsigned int modelHash;         /* 0x20 */
    char pad_24[0x10];
} MobyForm;

struct MobyInterface;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[8];
    const struct MobyInterface *methods;    /* 0x10 */
    char pad_14[0x37];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnimCallback)(struct Moby *moby);    /* 0xB0 */
} MobyAnim;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[2];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    PiggyNormalContent *state;      /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    unsigned int unk_68;            /* 0x68 */
    char pad_6C[4];
    float timer;                    /* 0x70 */
    char pad_74[4];
    unsigned int unk_78 : 16;       /* 0x78 */
    unsigned int unk_7A : 4;        /* 0x7A */
    unsigned int unk_7A_4 : 12;
} Moby;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct ArenaPlayAnimConfig {
    char data[0x18];
} ArenaPlayAnimConfig;

extern const char _vt$18PiggyNormalContent[];
extern const ArenaPlayAnimConfig D_L03_002D78E8;
extern const ArenaPlayAnimConfig D_L03_002D7900;
extern const ArenaPlayAnimConfig D_L03_002D7918;
extern int D_L03_00295EB4;
extern WorldGrid G_dynaGrid[];

extern StateMachine *func_L03_102BF0(StateMachine *self);
extern void PiggyNormal_PostAnimCallback__FP4Moby(Moby *moby);
extern void Add__12StateMachineP5State(StateMachine *self, State *state);
extern void Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(ArenaPlayAnim *self, const ArenaPlayAnimConfig *config, int flag);
extern void Init__17ArenaStateMachineP4Moby(StateMachine *self, Moby *moby);
extern void Setup__12StateMachinePvi(StateMachine *self, void *data, int size);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

/* Constructs the content in the memory the moby already owns. */
static __inline__ void ConstructContent(PiggyNormalContent *self)
{
    if (self != 0) {
        self->vtbl = _vt$18PiggyNormalContent;
        func_L03_102BF0(&self->machine);
        self->effects.head = 0;
    }
}

static __inline__ void InitIdle(ArenaIdle *self, const void *config)
{
    self->config = config;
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

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

int PiggyNormal_Init__FP4Moby(Moby *self)
{
    PiggyNormalContent *content = self->state;

    ConstructContent(content);
    self->flags |= 0x1400;
    self->unk_7A = 2;
    self->anim->postAnimCallback = PiggyNormal_PostAnimCallback__FP4Moby;

    Add__12StateMachineP5State(&content->machine, &content->enter.base);
    Add__12StateMachineP5State(&content->machine, &content->leave.base);
    Add__12StateMachineP5State(&content->machine, &content->playAnim.base);
    Add__12StateMachineP5State(&content->machine, &content->idle.base);
    Add__12StateMachineP5State(&content->machine, &content->chase);
    Add__12StateMachineP5State(&content->machine, &content->wander);
    Add__12StateMachineP5State(&content->machine, &content->revert);
    Add__12StateMachineP5State(&content->machine, &content->explode);

    Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(&content->playAnim, &D_L03_002D78E8, 1);
    Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(&content->enter, &D_L03_002D7900, 1);
    Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(&content->leave, &D_L03_002D7918, 1);
    InitIdle(&content->idle, 0);
    Init__17ArenaStateMachineP4Moby(&content->machine, self);
    Setup__12StateMachinePvi(&content->machine, content->transientData, D_L03_00295EB4);

    content->effects.head = 0;
    self->flags |= 0x40;
    content->unk_73 = 0xFF;
    self->unk_68 = 0xFFFFFFFF;
    GU_ClampToFloor__FP4VEC3fPfb(&self->pos, 0.2f, 0, 1);
    InitTransient(&content->link, self);
    AddTransient(&content->link, GetCollisionAttributes(self) | 0x10);
    return 1;
}
