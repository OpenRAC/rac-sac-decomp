/* KlunkKingpin_Init__FP4Moby -- 1036 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the Kingpin suit up for the final fight: builds its states, picks how it
 * circles the player, enters it in the world grid and enlarges it. The effect list
 * is cleared twice, by the construction and again near the end. Only the
 * construction is skipped when there is no content; the rest uses it untested.
 *
 * Adapted from rac-sac-decomp src/levels/30_boss/Klunk_Init__FP4Moby.c.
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

typedef struct QUAT {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} QUAT;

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

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnimCallback)(struct Moby *moby);        /* 0xB0 */
} MobyAnim;

typedef struct ApeObj {
    char pad_000[0x130];
    unsigned long long renderFlags; /* 0x130 */
} ApeObj;

/* The navigation data comes first, the links of the suit follow it. */
typedef struct Navigate {
    char pad_00[0x34];
    struct Moby *unk_34;            /* 0x34 */
    char pad_38[0x10];
    struct Moby *unk_48;            /* 0x48 */
} Navigate;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                         /* 0x0E */
    unsigned char grid;                         /* 0x0F */
    const struct Moby *owner;                   /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

/* Circling around the player: how far, which way and for how long. */
typedef struct FinalBossCircleStrafe {
    float radius;                   /* 0x00 */
    int timer;                      /* 0x04 */
    unsigned char clockwise;        /* 0x08 */
    int duration;                   /* 0x0C */
} FinalBossCircleStrafe;

typedef struct FinalBossCircleStrafeConfig {
    int unk_00;                     /* 0x00 */
    int minDuration;                /* 0x04 */
    int maxDuration;                /* 0x08 */
    float minRadius;                /* 0x0C */
    float maxRadius;                /* 0x10 */
} FinalBossCircleStrafeConfig;

typedef struct FinalBossMovementConfig FinalBossMovementConfig;

typedef struct FinalBossMovement {
    char pad_00[0x20];
    QUAT upperRotation;             /* 0x20 */
    char pad_30[0x1C];
} FinalBossMovement;

/* One behaviour of its owner; every kind of state has its own vtable. */
typedef struct State {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct StateMachine {
    char pad_00[0x10];
    struct Moby *moby;              /* 0x10 */
    int anim;                       /* 0x14 */
} StateMachine;

typedef struct KingpinStates {
    State windFireAttack;           /* 0x00 */
    State pimpCaneAttack;           /* 0x0C */
    State wait;                     /* 0x18 */
    State jumpFromChamber;          /* 0x24 */
    State suitWait;                 /* 0x30 */
    StateMachine machine;           /* 0x3C */
} KingpinStates;

typedef struct KingpinContent {
    float health;                   /* 0x00 */
    const void *vtbl;               /* 0x04 */
    KingpinStates states;           /* 0x08 */
    FinalBossMovement movement;     /* 0x5C */
    FinalBossCircleStrafe strafe;   /* 0xA8 */
    WorldGridTransientLink link;    /* 0xB8 */
    int timer;                      /* 0xD0 */
    unsigned char active;           /* 0xD4 */
    unsigned char activating;       /* 0xD5 */
    int unk_D8;                     /* 0xD8 */
    unsigned char inChamber;        /* 0xDC */
    signed char healthBar;          /* 0xDD */
    int effects;                    /* 0xE0 */
    char transientData[4];          /* 0xE4 */
} KingpinContent;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[3];
    MobyAnim *anim;                 /* 0x48 */
    ApeObj *object;                 /* 0x4C */
    char pad_50[4];
    Navigate *params;               /* 0x54 */
    KingpinContent *state;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern const char _vt$19KlunkKingpinContent[];
extern WorldGrid G_dynaGrid[];
extern int G_levelId;
extern int D_L30_0025D9B4;
extern const FinalBossCircleStrafeConfig D_L30_00298D08;
extern const FinalBossMovementConfig D_L30_0025D9C0;

extern int rand(void);
extern KingpinStates *__Q219KlunkKingpinContent5State(KingpinStates *self);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate,
                                                                      Moby *moby, int type,
                                                                      void *data);
extern void Add__12StateMachineP5State(StateMachine *self, State *state);
extern void Setup__12StateMachinePvi(StateMachine *self, void *data, int size);
extern void KlunkKingpin_PostAnimCallback__FP4Moby(Moby *moby);
extern void FinalBossMovement_Init__FP17FinalBossMovementP4MobyPC23FinalBossMovementConfig(
    FinalBossMovement *self, Moby *moby, const FinalBossMovementConfig *config);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int loop, int restart, float start);

static __inline__ void InitQuat(QUAT *q)
{
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = 1.0f;
}

/* Constructs the content in the memory the moby already owns. */
static __inline__ void ConstructContent(KingpinContent *self)
{
    if (self != 0) {
        self->vtbl = _vt$19KlunkKingpinContent;
        __Q219KlunkKingpinContent5State(&self->states);
        InitQuat(&self->movement.upperRotation);
        self->effects = 0;
    }
}

static __inline__ float RandomUpTo(float range)
{
    return range * (rand() * (1.0f / 2147483648.0f));
}

static __inline__ float RandomFloat(float min, float max)
{
    return min + RandomUpTo(max - min);
}

static __inline__ int RandomBelow(int count)
{
    return count != 0 ? rand() % count : 0;
}

static __inline__ int RandomInt(int min, int max)
{
    return min + RandomBelow(max - min);
}

static __inline__ void InitStrafe(FinalBossCircleStrafe *self,
                                  const FinalBossCircleStrafeConfig *config)
{
    self->radius = RandomFloat(config->minRadius, config->maxRadius);
    self->duration = RandomInt(config->minDuration, config->maxDuration);
    self->clockwise = rand() & 1;
    self->timer = 0;
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void ScaleMatrix(MATRIX4 *m, float scale)
{
    Scale((VEC3 *)&m->row[0], scale);
    Scale((VEC3 *)&m->row[1], scale);
    Scale((VEC3 *)&m->row[2], scale);
}

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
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

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

int KlunkKingpin_Init__FP4Moby(Moby *self)
{
    Navigate *navigate = self->params;
    KingpinContent *content = self->state;
    StateMachine *machine;

    if (navigate->unk_34 == 0 || navigate->unk_48 == 0
        || !Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(navigate, self, 0, 0))
        return 0;
    ConstructContent(content);

    machine = &content->states.machine;
    machine->moby = self;
    Add__12StateMachineP5State(machine, &content->states.windFireAttack);
    Add__12StateMachineP5State(machine, &content->states.pimpCaneAttack);
    Add__12StateMachineP5State(machine, &content->states.wait);
    Add__12StateMachineP5State(machine, &content->states.jumpFromChamber);
    Add__12StateMachineP5State(machine, &content->states.suitWait);
    Setup__12StateMachinePvi(machine, content->transientData, D_L30_0025D9B4);
    content->active = 0;
    content->inChamber = 1;
    content->activating = 0;
    content->unk_D8 = 0;
    self->anim->postAnimCallback = KlunkKingpin_PostAnimCallback__FP4Moby;
    FinalBossMovement_Init__FP17FinalBossMovementP4MobyPC23FinalBossMovementConfig(
        &content->movement, self, &D_L30_0025D9C0);
    InitStrafe(&content->strafe, &D_L30_00298D08);
    content->health = ENEMYSTATS_GetHealth__FUiUib(0x88D45F7B, G_levelId,
                                                   GLOBALVARS_IsInReplayMode__Fv());
    content->healthBar = -1;
    content->timer = 0;

    InitTransient(&content->link, self);
    AddTransient(&content->link, GetCollisionAttributes(self) | 0x10);
    self->flags |= 0x40000;
    ScaleMatrix(&self->matrix, 1.8f);
    content->effects = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
    if (self->object != 0)
        self->object->renderFlags &= ~(1LL << 49);
    return 1;
}
