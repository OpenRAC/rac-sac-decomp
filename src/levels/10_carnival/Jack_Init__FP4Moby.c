/* Jack_Init__FP4Moby -- 760 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets Jack up for the carnival: builds his state machine, reads his health, places
 * him at the start of his path and enters him in the dynamic world grid.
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
    char pad_18[0x14];
    float scale;                    /* 0x2C */
    char pad_30[4];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby Moby;

typedef struct Sub {
    char pad_00[0x98];
    char blendInfo[0x18];           /* 0x98 */
    void (*postAnim)(Moby *self);   /* 0xB0 */
    void (*modifyJoints)(Moby *self);   /* 0xB4 */
} Sub;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47;
    Sub *sub;                       /* 0x48 */
    char pad_4C[8];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
    unsigned int unk_78_0 : 16;     /* 0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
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

/* One behaviour of a character; every kind of state has its own vtable. */
typedef struct State {
    int f0;                         /* 0x00 */
    int f4;                         /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *owner;                    /* 0x10 */
} StateMachine;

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

typedef struct Path {
    char pad_00[4];
    VEC3 *points;                   /* 0x04 */
} Path;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct JackParams {
    Path *path;                     /* 0x00 */
    void *unk_04;                   /* 0x04 */
    char pad_08[0x2C];
    MobyLink link;                  /* 0x34 */
} JackParams;

/* Everything the states of the machine share. */
typedef struct JackData {
    VEC3 target;                    /* 0x00 */
    int pathIndex;                  /* 0x0C */
    int unk_10;                     /* 0x10 */
    int unk_14;                     /* 0x14 */
    unsigned char unk_18;           /* 0x18 */
    unsigned char unk_19;           /* 0x19 */
} JackData;

typedef struct JackContent {
    float health;                   /* 0x00 */
    const void *vtbl;               /* 0x04 */
    WorldGridTransientLink link;    /* 0x08 */
    char pad_20[4];
    StateMachine machine;           /* 0x24 */
    JackData data;                  /* 0x38 */
    char buffer[0x40];              /* 0x54 */
    char *bufferStart;              /* 0x94 */
    int bufferCount;                /* 0x98 */
    float unk_9C;                   /* 0x9C */
    int unk_A0;                     /* 0xA0 */
    State walkPath;                 /* 0xA4 */
    State throwHat;                 /* 0xB0 */
    int setup;                      /* 0xBC */
} JackContent;

/* Count the state machine is set up with. */
typedef struct MachineSize {
    int count;                      /* 0x00 */
} MachineSize;

extern const char _vt$5State[];
extern const char _vt$12EnemyContent[];
extern const char _vt$18JackState_WalkPath[];
extern const char _vt$18JackState_ThrowHat[];
extern int G_levelId;
extern MachineSize D_L10_0026E0B4;

extern StateMachine *__12StateMachine(StateMachine *self);
extern void Add__12StateMachineP5State(StateMachine *self, State *state);
extern void Setup__12StateMachinePvi(StateMachine *self, void *data, int count);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int type, unsigned int level, int replay);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void Jack_PostAnimCB__FP4Moby(Moby *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

/* Builds the content in the memory the moby came with. */
static __inline__ void ConstructContent(JackContent *self)
{
    if (self != 0) {
        self->vtbl = _vt$12EnemyContent;
        __12StateMachine(&self->machine);
        self->unk_A0 = 0;
        InitState(&self->walkPath, _vt$18JackState_WalkPath);
        InitState(&self->throwHat, _vt$18JackState_ThrowHat);
    }
}

static __inline__ void CopyVector(VEC3 *to, const VEC3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static __inline__ void SetOwner(StateMachine *self, Moby *owner)
{
    self->owner = owner;
}

int Jack_Init__FP4Moby(Moby *self)
{
    JackParams *params = self->params;
    JackContent *content;

    if (params->path == 0)
        return 0;
    if (params->unk_04 == 0)
        return 0;
    content = self->state;
    ConstructContent(content);
    self->sub->postAnim = Jack_PostAnimCB__FP4Moby;
    self->drawDistance = 0;
    self->unk_78_16 = 2;
    self->flags |= 0x41400;
    content->data.unk_19 = 0;
    content->data.unk_18 = 0;
    content->data.unk_14 = 0;
    content->health = ENEMYSTATS_GetHealth__FUiUib(0x9EEF046C, G_levelId,
                                                   GLOBALVARS_IsInReplayMode__Fv());
    content->bufferStart = content->buffer;
    content->bufferCount = 0;
    content->unk_9C = 0.85f;
    CopyVector(&content->data.target, params->path->points);
    content->data.pathIndex = 0;
    content->data.unk_10 = 0;
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link, 0);
    Add__12StateMachineP5State(&content->machine, &content->throwHat);
    Add__12StateMachineP5State(&content->machine, &content->walkPath);
    SetOwner(&content->machine, self);
    Setup__12StateMachinePvi(&content->machine, &content->setup, D_L10_0026E0B4.count);
    GU_ClampToFloor__FP4VEC3fPfb(&self->matrix.row[3], 0.2f, 0, 1);
    InitTransient(&content->link, self);
    AddTransient(&content->link, GetCollisionAttributes(self) | 0x10);
    content->unk_A0 = 0;
    self->flags |= 0x8000000;
    return 1;
}
