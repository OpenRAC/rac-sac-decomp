/* FloatingMine_Init__FP4Moby -- 404 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds the mine to its enemy controller, ties its navigation data to it and
 * puts it into the dynamic world grid. Fails without a controller.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ArenaWeight_Init__FP4Moby.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct EffectCallbackManager {
    void *head;                     /* 0x00 */
} EffectCallbackManager;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const struct Moby *owner;       /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct FloatingMineState {
    WorldGridTransientLink link;    /* 0x00 */
    unsigned int slot;              /* 0x18 */
    EffectCallbackManager effects;  /* 0x1C */
    int sound;                      /* 0x20 */
} FloatingMineState;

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

typedef struct Navigate {
    char pad_00[0x34];
} Navigate;

typedef struct FloatingMineParams {
    Navigate navigate;              /* 0x00 */
    struct Moby *controller;        /* 0x34 */
} FloatingMineParams;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
} Moby;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct SoundHandle {
    unsigned int value;             /* 0x00 */
} SoundHandle;

extern SoundHandle G_invalidSoundHandle;
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy, Navigate *navigate,
                                                      float radius, float height);
extern int Navigate_FixLinks__FP8Navigate(Navigate *navigate);
extern void Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate, Moby *moby, int type,
                                                                       void *data);
extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);

extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    return attributes;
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

static __inline__ void InitEffects(EffectCallbackManager *manager)
{
    manager->head = 0;
}

int FloatingMine_Init__FP4Moby(Moby *self)
{
    FloatingMineParams *params = self->params;
    FloatingMineState *state = self->state;

    if (params->controller == 0)
        return 0;
    state->slot = EnemyController_Add__FP4MobyT0P8Navigateff(params->controller, self, &params->navigate, 0.822f,
                                                             0.822f);
    Navigate_FixLinks__FP8Navigate(&params->navigate);
    Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(&params->navigate, self, 0, 0);
    InitEffects(&state->effects);
    state->sound = G_invalidSoundHandle.value;
    InitTransient(&state->link, self);
    AddTransient(&state->link, GetFormAttributes(self) | 0x1410);
    self->color = 0xFF00FF00;
    return 1;
}
