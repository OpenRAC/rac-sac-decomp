/* RoboRatchet_Init__FP4Moby -- 1072 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the robot Ratchet of the final fight: navigation, content block,
 * state machine, movement, animation, idle timer, health, crossbow and grid
 * link. It is drawn 1.8 times as large as its model.
 * The effects field of the content block is cleared twice.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;

typedef struct Moby Moby;
typedef struct WorldGridTransientLink WorldGridTransientLink;

typedef struct {
    char pad_00[0xC];
    int unk_0C;
    int unk_10;
    int unk_14;
    char pad_18[0x1C];
} MobyForm;

typedef struct {
    int unk_00;
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x43];
    unsigned char category;     /* 0x4B */
} MobyType;

typedef struct {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby); /* 0xB0 */
} MobyAnim;

typedef struct {
    char pad_00[0x130];
    long long flags;            /* 0x130 */
} MobyObject;

typedef struct {
    char navigate[0x34];        /* 0x00 */
    int link_34;                /* 0x34 */
    char pad_38[0x10];
    int link_48;                /* 0x48 */
} RoboRatchetParams;

typedef struct { int unk[3]; } State;

typedef struct {
    State state[5];
} RoboRatchetStates;

typedef struct {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    float scale;                /* 0x0C */
} MoveTarget;

typedef struct {
    float time;                 /* 0x00 */
    int count;                  /* 0x04 */
    unsigned char side;         /* 0x08 */
    int limit;                  /* 0x0C */
} IdleTimer;

struct WorldGridTransientLink {
    WorldGridTransientLink *next; /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;         /* 0x0E */
    unsigned char grid;         /* 0x0F */
    Moby *owner;                /* 0x10 */
    WorldGridTransientLink *previous; /* 0x14 */
};

typedef struct {
    float health;               /* 0x000 */
    const void *vtable;         /* 0x004 */
    RoboRatchetStates states;   /* 0x008 */
    StateMachine machine;       /* 0x044 */
    char anim[0x24];            /* 0x058 */
    char movement[0x20];        /* 0x07C */
    MoveTarget target;          /* 0x09C */
    char pad_AC[0x1C];
    IdleTimer idle;             /* 0x0C8 */
    int unk_D8;
    int unk_DC;
    WorldGridTransientLink link; /* 0x0E0 */
    int unk_F8;
    unsigned char unk_FC;
    unsigned char unk_FD;
    unsigned char unk_FE;
    unsigned char unk_FF;
    signed char unk_100;
    int unk_104;
    int effects;                /* 0x108 */
    char transient[4];          /* 0x10C */
} RoboRatchetContent;

struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[3];
    MobyAnim *anim;             /* 0x48 */
    MobyObject *object;         /* 0x4C */
    int unk_50;
    RoboRatchetParams *params;  /* 0x54 */
    RoboRatchetContent *content; /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
};

typedef struct {
    int unk_00;
    int minLimit;               /* 0x04 */
    int maxLimit;               /* 0x08 */
    float minTime;              /* 0x0C */
    float maxTime;              /* 0x10 */
} IdleConfig;

typedef struct { char pad_00[0x68]; } WorldGrid;
typedef struct FinalBossMovementConfig FinalBossMovementConfig;

extern int D_L30_0025DF3C;
extern const FinalBossMovementConfig D_L30_0025DF40;
extern const IdleConfig D_L30_00299860;
extern const char _vt$18RoboRatchetContent[];
extern int G_levelId;
extern WorldGrid G_dynaGrid[];

extern int rand(void);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(void *navigate, Moby *moby, int type, void *data);
extern RoboRatchetStates *__Q218RoboRatchetContent5State(RoboRatchetStates *self);
extern void Add__12StateMachineP5State(StateMachine *self, State *state);
extern void Setup__12StateMachinePvi(StateMachine *self, void *data, int size);
extern void FinalBossMovement_Init__FP17FinalBossMovementP4MobyPC23FinalBossMovementConfig(void *movement, Moby *moby, const FinalBossMovementConfig *config);
extern void FinalBossAnim_Init__FP13FinalBossAnimP4Moby(void *anim, Moby *moby);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int id, unsigned int level, int replay);
extern void RoboRatchet_EquipCrossbow__FP4Moby(Moby *moby);
extern void RoboRatchet_PostAnimCallback__FP4Moby(Moby *moby);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);

static __inline__ void ConstructTarget(MoveTarget *self)
{
    self->unk_00 = 0;
    self->unk_04 = 0;
    self->unk_08 = 0;
    self->scale = 1.0f;
}

static __inline__ RoboRatchetContent *Construct(RoboRatchetContent *self)
{
    if (self != 0) {
        self->vtable = _vt$18RoboRatchetContent;
        __Q218RoboRatchetContent5State(&self->states);
        ConstructTarget(&self->target);
        self->effects = 0;
    }
    return self;
}

static __inline__ void SetOwner(StateMachine *self, Moby *moby)
{
    self->moby = moby;
}

static __inline__ float Rand01(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * Rand01();
}

static __inline__ int RandInt(int count)
{
    if (count != 0) {
        return rand() % count;
    }
    return 0;
}

static __inline__ int RandIntRange(int lo, int hi)
{
    return lo + RandInt(hi - lo);
}

static __inline__ void InitIdle(IdleTimer *self, const IdleConfig *config)
{
    self->time = RandRange(config->minTime, config->maxTime);
    self->limit = RandIntRange(config->minLimit, config->maxLimit);
    self->side = rand() & 1;
    self->count = 0;
}

static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ unsigned int GetAttributes(const Moby *moby)
{
    MobyForm *form = &moby->type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int attributes = base | 0x81;

    if (form->unk_0C == 0) {
        attributes = plain;
    }
    if (form->unk_10 != 0) {
        attributes |= 0x100;
    }
    if (form->unk_14 != 0) {
        attributes |= 0x200;
    }
    if (moby->type->category == 1) {
        attributes |= 0x800;
    }
    if ((moby->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    return attributes;
}

static __inline__ void InitLink(WorldGridTransientLink *link, Moby *moby, unsigned int extra)
{
    VEC3 min;
    VEC3 max;
    unsigned int attributes;

    link->kind = 2;
    link->owner = moby;
    link->previous = 0;
    link->next = 0;
    attributes = GetAttributes(moby) | extra;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner)) {
        AddToGrid(link, &min, &max, attributes, SelectGrid(&min, &max));
    }
}

static __inline__ void ScaleRow(VEC4 *row, float scale)
{
    row->x *= scale;
    row->y *= scale;
    row->z *= scale;
}

int RoboRatchet_Init__FP4Moby(Moby *self)
{
    RoboRatchetParams *params = self->params;
    RoboRatchetContent *content = self->content;

    if (params->link_34 == 0 || params->link_48 == 0 || !Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(params, self, 0, 0)) {
        return 0;
    }
    Construct(content);
    SetOwner(&content->machine, self);
    Add__12StateMachineP5State(&content->machine, &content->states.state[0]);
    Add__12StateMachineP5State(&content->machine, &content->states.state[1]);
    Add__12StateMachineP5State(&content->machine, &content->states.state[2]);
    Add__12StateMachineP5State(&content->machine, &content->states.state[3]);
    Add__12StateMachineP5State(&content->machine, &content->states.state[4]);
    Setup__12StateMachinePvi(&content->machine, content->transient, D_L30_0025DF3C);
    content->unk_FC = 0;
    content->unk_FD = 0;
    content->unk_FE = 1;
    content->unk_FF = 1;
    FinalBossMovement_Init__FP17FinalBossMovementP4MobyPC23FinalBossMovementConfig(content->movement, self, &D_L30_0025DF40);
    FinalBossAnim_Init__FP13FinalBossAnimP4Moby(content->anim, self);
    content->unk_F8 = 0;
    content->unk_D8 = 0;
    content->unk_DC = 0;
    InitIdle(&content->idle, &D_L30_00299860);
    content->health = ENEMYSTATS_GetHealth__FUiUib(0x8FC03FBE, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    RoboRatchet_EquipCrossbow__FP4Moby(self);
    InitLink(&content->link, self, 0x10);
    self->anim->postAnim = RoboRatchet_PostAnimCallback__FP4Moby;
    content->unk_100 = -1;
    content->unk_104 = 0;
    self->flags |= 0x40020;
    ScaleRow(&self->right, 1.8f);
    ScaleRow(&self->up, 1.8f);
    ScaleRow(&self->forward, 1.8f);
    content->effects = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
    if (self->object != 0) {
        self->object->flags &= ~(1LL << 49);
    }
    return 1;
}
