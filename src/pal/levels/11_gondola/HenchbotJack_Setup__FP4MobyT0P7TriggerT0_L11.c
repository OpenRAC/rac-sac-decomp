/* HenchbotJack_Setup__FP4MobyT0P7TriggerT0 -- 536 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Readies a henchbot that is about to jump out of its box: navigation, the entry
 * in the world grid, the enemy controller, the start delay and the launch state.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Doppleganger_Spawn__FP4Moby.c.
 */

#define DEG_TO_RAD(degrees) ((degrees) / 180.0f * 3.14159265f)

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct Moby Moby;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                    /* +0x0C */
    int blocksPlayer;                 /* +0x10 */
    int blocksCamera;                 /* +0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                  /* +0x04 */
    char pad_08[0x43];
    unsigned char category;           /* +0x4B */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                   /* +0x40 */
    unsigned char form;               /* +0x44 */
    char pad_45[0x13];
    struct HenchbotJackContent *content; /* +0x58 */
    char pad_5C[8];
    unsigned int flags;               /* +0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;         /* +0x74 */
};

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;      /* +0x00 */
    char pad_04[0xA];
    unsigned char kind;                       /* +0x0E */
    unsigned char grid;                       /* +0x0F */
    const Moby *owner;                        /* +0x10 */
    struct WorldGridTransientLink **previous; /* +0x14 */
} WorldGridTransientLink;

typedef struct Navigate {
    char pad_00[8];
    VEC2 target;                      /* +0x08 */
    void *trigger;                    /* +0x10 */
    char pad_14[4];
    Moby *unk_18;                     /* +0x18 */
    char pad_1C[0x18];
} Navigate;

typedef struct AlertData {
    int unk_00;
    int unk_04;
    int unk_08;
} AlertData;

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                       /* +0x10 */
} StateMachine;

typedef struct HenchbotJackContent {
    float health;                     /* +0x000 */
    const void *vtbl;                 /* +0x004 */
    WorldGridTransientLink link;      /* +0x008 */
    Navigate navigate;                /* +0x020 */
    int enemyIndex;                   /* +0x054 */
    Moby *controller;                 /* +0x058 */
    AlertData alertData;              /* +0x05C */
    char pad_068[0x1C];
    float delay;                      /* +0x084 */
    float unk_088;                    /* +0x088 */
    unsigned char unk_08C;            /* +0x08C */
    StateMachine machine;             /* +0x090 */
    State goToTarget;                 /* +0x0A4 */
    char pad_0B0[0x20];
    State stuck;                      /* +0x0D0 */
    char pad_0DC[0x10];
    State launch;                     /* +0x0EC */
    State getHit;                     /* +0x0F8 */
    char pad_104[0xC];
    State death;                      /* +0x110 */
    State melee;                      /* +0x11C */
    char pad_128[0xC];
    State turn;                       /* +0x134 */
    char pad_140[8];
    char transient[4];                /* +0x148 */
} HenchbotJackContent;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern const char D_L11_002C57D0[];
extern int rand(void);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate,
    Moby *moby, int type, void *data);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy,
    Navigate *navigate, float radius, float height);
extern void Init__18HenchbotGoToTargetPC24HenchbotGoToTargetConfigP8NavigateP5StateT3P4MobyUi(
    State *self, const void *config, Navigate *navigate, State *arrived, State *blocked,
    Moby *target, unsigned int flags);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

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

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

void HenchbotJack_Setup__FP4MobyT0P7TriggerT0(Moby *self, Moby *box, void *trigger,
                                              Moby *controller)
{
    HenchbotJackContent *content = self->content;

    content->navigate.unk_18 = box;
    content->navigate.trigger = trigger;
    Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(&content->navigate, self, 0, 0);

    InitTransient(&content->link, self);
    AddTransient(&content->link, GetCollisionAttributes(self) | 0x10);

    content->controller = controller;
    content->enemyIndex = EnemyController_Add__FP4MobyT0P8Navigateff(controller, self,
        &content->navigate, 0.8f, 1.0f);
    content->delay = RandomFloat(DEG_TO_RAD(180.0f) * (1.0f / 25.0f), DEG_TO_RAD(540.0f) * (1.0f / 25.0f));
    Init__18HenchbotGoToTargetPC24HenchbotGoToTargetConfigP8NavigateP5StateT3P4MobyUi(
        &content->goToTarget, D_L11_002C57D0, &content->navigate, &content->turn,
        &content->stuck, controller, content->enemyIndex);
    SetActiveState__12StateMachineP5State(&content->machine, &content->launch);
}
