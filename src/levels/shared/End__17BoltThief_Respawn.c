/* End__17BoltThief_Respawn -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the thief back into the dynamic world grid and into its group of enemies
 * when the respawn is over.
 */

typedef struct Moby Moby;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[8];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Navigate {
    char pad_00[0x34];
    Moby *controller;               /* 0x34 */
} Navigate;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct BoltThiefState {
    char pad_00[8];
    WorldGridTransientLink link;    /* 0x08 */
    char pad_20[0x1C];
    unsigned char enemyIndex;       /* 0x3C */
    char pad_3D[3];
    int field_40;                   /* 0x40 */
    char pad_44[0x84];
    unsigned char field_C8;         /* 0xC8 */
} BoltThiefState;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    Navigate *params;               /* 0x54 */
    BoltThiefState *state;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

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

static __inline__ int HasFlag(unsigned int flags, int bit)
{
    return (flags >> bit) & 1;
}

static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    return GetFormAttributes(moby, HasFlag(moby->flags, 3));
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

typedef struct StateContext {
    char pad_00[0xC];
    void *data;                   /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct BoltThief_Respawn {
    int unk_00;
    StateContext *context;          /* 0x04 */
} BoltThief_Respawn;

extern void BoltThief_Moved__FP4Moby(Moby *moby);
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy, Navigate *navigate, float radius, float height);

void End__17BoltThief_Respawn(BoltThief_Respawn *self)
{
    Moby *moby = self->context->moby;
    BoltThiefState *state = moby->state;
    Navigate *navigate = moby->params;

    AddTransient(&state->link, GetCollisionAttributes(moby) | 0x10);
    BoltThief_Moved__FP4Moby(moby);
    state->enemyIndex = EnemyController_Add__FP4MobyT0P8Navigateff(navigate->controller, moby, navigate, 0.75f, 0.75f);
    state->field_C8 = 1;
    state->field_40 = 0;
}
