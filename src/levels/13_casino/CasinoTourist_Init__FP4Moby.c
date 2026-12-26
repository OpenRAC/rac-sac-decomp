/* CasinoTourist_Init__FP4Moby -- 1140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a tourist of the casino: his place in the world grid, his navigation, the spring of his
 * head and his states. Every tourist gets the states that run away, walk back and turn, a first
 * animation and the surprise. A tourist who plays cards also gets the card animation, the others
 * get three more animations, two of them with a probability. Returns 0 when the navigation cannot
 * be set up, otherwise 1.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;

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
    char pad_00[0x20];
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[3];
    Sub *sub;                   /* 0x48 */
    char pad_4C[8];
    struct CasinoTouristParams *params;     /* 0x54 */
    struct CasinoTouristContent *content;   /* 0x58 */
    char pad_5C[8];
    int flags;                  /* 0x64 */
    char pad_68[8];
    float timer;                /* 0x70 */
};

typedef struct Navigate {
    char pad_00[0x34];
} Navigate;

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

/* The placed parameters begin with the navigation data. */
typedef struct CasinoTouristParams {
    Navigate navigate;          /* 0x00 */
    Moby *controller;           /* 0x34 */
    int unk_38;
    unsigned char playsCards;   /* 0x3C */
} CasinoTouristParams;

typedef struct SPRING_V4 {
    char pad_00[0x3C];
} SPRING_V4;

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct PlayAnim {
    State base;
    char pad_0C[0xC];
} PlayAnim;

typedef struct PlayAnimProb {
    PlayAnim anim;
    float probability;          /* 0x18 */
} PlayAnimProb;

typedef struct CasinoTouristContent {
    int unk_00;                 /* 0x000 */
    const void *vtbl;           /* 0x004 */
    WorldGridTransientLink link;    /* 0x008 */
    NavMeshUserData navData;    /* 0x020 */
    SPRING_V4 spring;           /* 0x024 */
    StateMachine machine;       /* 0x060 */
    PlayAnim playAnim;          /* 0x074 */
    PlayAnimProb playAnimProb;  /* 0x08C */
    PlayAnim playAnim2;         /* 0x0A8 */
    PlayAnimProb playAnimProb2; /* 0x0C0 */
    PlayAnim playCards;         /* 0x0DC */
    PlayAnim surprise;          /* 0x0F4 */
    char hysteric[0x24];        /* 0x10C */
    char walkBack[0x20];        /* 0x130 */
    char turn[0x28];            /* 0x150 */
    int unk_178;                /* 0x178 */
    VEC3 startPos;              /* 0x17C */
    VEC4 startForward;          /* 0x188 */
    void *effectMan;            /* 0x198 */
    char transient[4];          /* 0x19C */
} CasinoTouristContent;

extern WorldGrid G_dynaGrid[];
extern int D_L13_0025E330;
extern const char D_L13_0029CC30[];
extern const char D_L13_0029CC40[];
extern const char D_L13_0029CC50[];
extern const char D_L13_0029CC58[];
extern const char D_L13_0029CC60[];
extern const char D_L13_0029CC68[];
extern const char D_L13_0029CC70[];
extern const char D_L13_0029CC78[];
extern const char D_L13_0029CC80[];
extern CasinoTouristContent *__20CasinoTouristContent(CasinoTouristContent *self);
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy, Navigate *navigate, float radius, float height);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(NavMeshUserData *data, VEC4 *pos);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate, Moby *moby, int type, void *data);
extern void CasinoTourist_PostAnimCallback__FP4Moby(Moby *self);
extern void CasinoTourist_SetClothing__FP4Moby(Moby *self);
extern void GAMEUTIL_InitSpring_V4__FP9SPRING_V4P4VEC4fff(SPRING_V4 *spring, VEC4 *value, float time, float damping, float limit);
extern void Init__20BasicNavigateToPointPC26BasicNavigateToPointConfigP8NavigateP5StateT314GoToPointFlags(void *self, const void *config, Navigate *navigate, void *next, void *fallback, int flags);
extern void Init__21CasinoTouristPlayAnimPC25ReallyBasicPlayAnimConfigP5StateT2(void *self, const void *config, void *next, void *fallback);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, void *state);
extern void Add__12StateMachineP5State(StateMachine *machine, void *state);
extern void Setup__12StateMachinePvi(StateMachine *machine, void *data, int size);

/* Placement new: the constructor runs only for a non-null address. */
static __inline__ CasinoTouristContent *Construct(CasinoTouristContent *content)
{
    if (content != 0)
        __20CasinoTouristContent(content);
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

static __inline__ void SetUnkC5(Moby *moby, int value)
{
    if (moby->sub != 0 && moby->sub->object != 0)
        moby->sub->object->unk_C5 = value;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void InitPlayAnim(void *self, const void *config, void *next, void *fallback)
{
    Init__21CasinoTouristPlayAnimPC25ReallyBasicPlayAnimConfigP5StateT2(self, config, next, fallback);
}

static __inline__ void SetProbability(PlayAnimProb *self, float probability)
{
    self->probability = probability;
}

static __inline__ void InitNavigate(void *self, const void *config, Navigate *navigate, void *next)
{
    Init__20BasicNavigateToPointPC26BasicNavigateToPointConfigP8NavigateP5StateT314GoToPointFlags(self, config, navigate, next, 0, 0);
}

static __inline__ void SetMoby(StateMachine *machine, Moby *moby)
{
    machine->moby = moby;
}

int CasinoTourist_Init__FP4Moby(Moby *self)
{
    CasinoTouristContent *content = self->content;
    CasinoTouristParams *params = self->params;

    Construct(content);

    InitTransient(&content->link, self);
    AddTransient(&content->link, GetCollisionAttributes(self) | 0x1410);
    NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&content->navData, &self->pos);
    if (Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(&params->navigate, self, 1, &content->navData) == 0)
        return 0;
    EnemyController_Add__FP4MobyT0P8Navigateff(params->controller, self, &params->navigate, 0.5f, 0.5f);
    GAMEUTIL_InitSpring_V4__FP9SPRING_V4P4VEC4fff(&content->spring, 0, 0.05f, 0.4f, 100000.0f);
    self->timer = 0.0f;
    CopyVec3(&content->startPos, &self->pos);
    CopyVec4(&content->startForward, &self->forward);
    content->unk_178 = 0;
    self->sub->postAnim = CasinoTourist_PostAnimCallback__FP4Moby;
    CasinoTourist_SetClothing__FP4Moby(self);

    InitNavigate(content->hysteric, D_L13_0029CC30, &params->navigate, content->walkBack);
    InitNavigate(content->walkBack, D_L13_0029CC40, &params->navigate, content->turn);
    InitPlayAnim(content->turn, D_L13_0029CC50, &content->playAnim, 0);
    if (params->playsCards) {
        InitPlayAnim(&content->playAnim, D_L13_0029CC58, &content->playCards, 0);
        InitPlayAnim(&content->playCards, D_L13_0029CC78, &content->playAnim, 0);
    } else {
        InitPlayAnim(&content->playAnim, D_L13_0029CC58, &content->playAnimProb, 0);
        InitPlayAnim(&content->playAnimProb, D_L13_0029CC60, 0, 0);
        SetProbability(&content->playAnimProb, 0.6f);
        InitPlayAnim(&content->playAnim2, D_L13_0029CC68, &content->playAnimProb, &content->playAnimProb);
        InitPlayAnim(&content->playAnimProb2, D_L13_0029CC70, &content->playAnim, &content->playAnimProb);
        SetProbability(&content->playAnimProb2, 0.1f);
    }
    InitPlayAnim(&content->surprise, D_L13_0029CC80, content->hysteric, 0);

    SetMoby(&content->machine, self);
    Add__12StateMachineP5State(&content->machine, content->hysteric);
    Add__12StateMachineP5State(&content->machine, content->walkBack);
    Add__12StateMachineP5State(&content->machine, content->turn);
    Add__12StateMachineP5State(&content->machine, &content->playAnim);
    if (params->playsCards) {
        Add__12StateMachineP5State(&content->machine, &content->playCards);
    } else {
        Add__12StateMachineP5State(&content->machine, &content->playAnimProb);
        Add__12StateMachineP5State(&content->machine, &content->playAnim2);
        Add__12StateMachineP5State(&content->machine, &content->playAnimProb2);
    }
    Add__12StateMachineP5State(&content->machine, &content->surprise);
    Setup__12StateMachinePvi(&content->machine, content->transient, D_L13_0025E330);
    SetActiveState__12StateMachineP5State(&content->machine, &content->playAnim);
    SetUnkC5(self, 1);
    return 1;
}
