/* SpiderBot_Init__FP4Moby -- 832 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a spider bot: its alert data, its entry in the dynamic world grid, its
 * health, the states of its state machine and its joint manipulator.
 *
 * Adapted from rac-sac-decomp src/levels/shared/HenchbotA_Init__FP4Moby.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct Moby Moby;

typedef struct ANIM_Mixer {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);     /* 0xB0 */
} ANIM_Mixer;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                    /* 0x0C */
    int blocksPlayer;                 /* 0x10 */
    int blocksCamera;                 /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                  /* 0x04 */
    char pad_08[0x43];
    unsigned char category;           /* 0x4B */
} MobyType;

typedef struct SpiderBotParams {
    Moby *alertController;            /* 0x00 */
} SpiderBotParams;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                   /* 0x40 */
    unsigned char form;               /* 0x44 */
    char pad_45[3];
    ANIM_Mixer *mixer;                 /* 0x48 */
    char pad_4C[8];
    SpiderBotParams *params;          /* 0x54 */
    struct SpiderBotContent *content; /* 0x58 */
    char pad_5C[8];
    unsigned int flags;               /* 0x64 */
    char pad_68[0xE];
    unsigned char drawDistance;       /* 0x76 */
    unsigned char updateDistance;     /* 0x77 */
};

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

typedef struct ANIM_Manipulator {
    char pad_00[0x14];
    VEC4 rotation;                    /* 0x14 */
    char pad_24[0x10];
} ANIM_Manipulator;

/* A point on the ground plane. */
typedef struct PointXZ {
    float x;                          /* 0x0 */
    float z;                          /* 0x4 */
} PointXZ;

typedef struct Alert_Data {
    int unk_00;                       /* 0x00 */
    int unk_04;                       /* 0x04 */
    PointXZ point;                    /* 0x08 */
    int unk_10;                       /* 0x10 */
} Alert_Data;

typedef struct AlertBehaviorData {
    Alert_Data *alert;                 /* 0x00 */
    const void *config;               /* 0x04 */
    Moby *controller;                 /* 0x08 */
    char pad_0C[0x10];
} AlertBehaviorData;

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                       /* 0x10 */
} StateMachine;

/* A state that only needs its configuration. */
typedef struct ConfigState {
    State base;
    const void *config;               /* 0x0C */
} ConfigState;

typedef struct FireProjectileWithTurn {
    State base;
    char pad_0C[0xC];
} FireProjectileWithTurn;

typedef struct DeathState {
    State base;
    const void *config;               /* 0x0C */
    char pad_10[4];
} DeathState;

typedef struct GetHitState {
    State base;
    const void *config;               /* 0x0C */
    State *next;                      /* 0x10 */
} GetHitState;

typedef struct Hypnotized {
    State base;
    const void *config;               /* 0x0C */
    Alert_Data *alert;                 /* 0x10 */
    int unk_14;                       /* 0x14 */
} Hypnotized;

/* The state machine together with its states. */
typedef struct SpiderBotStates {
    StateMachine machine;             /* 0x00 */
    ConfigState idle;                 /* 0x14 */
    FireProjectileWithTurn fireShot;  /* 0x24 */
    DeathState death;                 /* 0x3C */
    GetHitState getHit;               /* 0x50 */
    Hypnotized hypnotized;            /* 0x64 */
} SpiderBotStates;

typedef struct SpiderBotContent {
    float health;                     /* 0x000 */
    const void *vtbl;                 /* 0x004 */
    WorldGridTransientLink link;      /* 0x008 */
    int unk_20;                       /* 0x020 */
    ANIM_Manipulator manipulator;     /* 0x024 */
    Alert_Data alert;                  /* 0x058 */
    AlertBehaviorData behavior;       /* 0x06C */
    VEC3 unk_88;                      /* 0x088 */
    SpiderBotStates states;           /* 0x094 */
    int unk_110;                      /* 0x110 */
    char transient[4];                /* 0x114 */
} SpiderBotContent;

/* Shared size of the transient state data. */
typedef struct TransientSize {
    int size;
} TransientSize;

extern const char _vt$12EnemyContent[];
extern VEC3 g_zeroVec3;
extern int G_levelId;
extern WorldGrid G_dynaGrid[];
extern TransientSize D_L29_0027F6E8;
extern const char D_L29_002C1E40[];
extern const char D_L29_002C1E70[];
extern const char D_L29_002C1E80[];
extern const char D_L29_002C1E88[];
extern const char D_L29_002C1E90[];
extern const char D_L29_002C1EE0[];
extern const char D_L29_002C1F00[];
extern SpiderBotStates *func_L29_10D110(SpiderBotStates *self);
extern void SpiderBot_PostAnimCallback__FP4Moby(Moby *moby);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern void Add__12StateMachineP5State(StateMachine *machine, State *state);
extern void Setup__12StateMachinePvi(StateMachine *machine, void *data, int size);
extern void Init__22FireProjectileWithTurnPC28FireProjectileWithTurnConfigPC28FireProjectileWithTurnParamsb(
    FireProjectileWithTurn *self, const void *config, const void *params, int flag);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(ANIM_Manipulator *manipulator, unsigned int joint,
                                                           unsigned int mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(ANIM_Mixer *mixer,
                                                                   ANIM_Manipulator *manipulator);

static __inline__ void SetVec4(VEC4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static __inline__ void SetVec3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

/* Constructs the content in the memory the moby already owns. */
static __inline__ void Construct(SpiderBotContent *self)
{
    if (self != 0) {
        self->vtbl = _vt$12EnemyContent;
        SetVec4(&self->manipulator.rotation, 0.0f, 0.0f, 0.0f, 1.0f);
        func_L29_10D110(&self->states);
        self->unk_110 = 0;
    }
}

static __inline__ void SetPoint(PointXZ *point, const VEC3 *pos)
{
    point->x = pos->x;
    point->z = pos->z;
}

static __inline__ void InitAlert(Alert_Data *alert)
{
    alert->unk_10 = 0;
    SetPoint(&alert->point, &g_zeroVec3);
    alert->unk_00 = 0;
    alert->unk_04 = 0;
}

static __inline__ void InitBehavior(AlertBehaviorData *self, const void *config, Alert_Data *alert)
{
    self->config = config;
    self->alert = alert;
}

static __inline__ void InitConfigState(ConfigState *self, const void *config)
{
    self->config = config;
}

static __inline__ void InitDeath(DeathState *self, const void *config)
{
    self->config = config;
}

static __inline__ void InitGetHit(GetHitState *self, const void *config, State *next)
{
    self->config = config;
    self->next = next;
}

static __inline__ void InitHypnotized(Hypnotized *self, const void *config, Alert_Data *alert)
{
    self->config = config;
    self->alert = alert;
    self->unk_14 = 0;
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

int SpiderBot_Init__FP4Moby(Moby *self)
{
    SpiderBotContent *content = self->content;
    SpiderBotParams *params = self->params;
    AlertBehaviorData *behavior;
    StateMachine *machine;

    Construct(content);
    self->mixer->postAnim = SpiderBot_PostAnimCallback__FP4Moby;
    if (params->alertController == 0)
        return 0;
    self->drawDistance = 40;
    self->updateDistance = 45;
    InitAlert(&content->alert);
    behavior = &content->behavior;
    InitBehavior(behavior, D_L29_002C1E40, &content->alert);
    behavior->controller = params->alertController;
    InitTransient(&content->link, self);
    AddTransient(&content->link, GetCollisionAttributes(self) | 0x10);
    content->health = ENEMYSTATS_GetHealth__FUiUib(0x24446D92, G_levelId, GLOBALVARS_IsInReplayMode__Fv());

    machine = &content->states.machine;
    Add__12StateMachineP5State(machine, &content->states.death.base);
    Add__12StateMachineP5State(machine, &content->states.getHit.base);
    Add__12StateMachineP5State(machine, &content->states.idle.base);
    Add__12StateMachineP5State(machine, &content->states.fireShot.base);
    Add__12StateMachineP5State(machine, &content->states.hypnotized.base);
    InitConfigState(&content->states.idle, D_L29_002C1E80);
    InitGetHit(&content->states.getHit, D_L29_002C1E70, 0);
    InitDeath(&content->states.death, D_L29_002C1E88);
    Init__22FireProjectileWithTurnPC28FireProjectileWithTurnConfigPC28FireProjectileWithTurnParamsb(
        &content->states.fireShot, D_L29_002C1E90, D_L29_002C1EE0, 1);
    InitHypnotized(&content->states.hypnotized, D_L29_002C1F00, &content->alert);
    machine->moby = self;
    Setup__12StateMachinePvi(machine, content->transient, D_L29_0027F6E8.size);
    content->unk_110 = 0;
    content->unk_20 = 0;
    SetVec3(&content->unk_88, 0.0f, 0.0f, 0.0f);
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&content->manipulator, 23, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->mixer, &content->manipulator);
    return 1;
}
