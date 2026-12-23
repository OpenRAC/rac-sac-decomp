/* PirateShared_InitMoby__FP4MobyP23PirateSharedExposedData -- 468 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up what all pirates share: navigation, the copied placement data, the
 * first target, the enemy controller and the link in the dynamic grid.
 * Returns 0 when one of the steps fails.
 *
 * Adapted from rac-sac-decomp src/levels/16_lab/Amoeboid_Spawn__FP4Moby.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;
typedef struct Navigate Navigate;

typedef struct MobyForm {
    char pad_00[0xC];
    void *hit;                  /* 0x0C */
    void *unk_10;               /* 0x10 */
    void *unk_14;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x43];
    unsigned char category;     /* 0x4B */
} MobyType;

/* The placement data, copied as a block without alignment. */
typedef struct PirateSharedExposedData {
    Navigate *navigate;         /* 0x00 */
    int unk_04;                 /* 0x04 */
    int unk_08;                 /* 0x08 */
    Moby *controller;           /* 0x0C */
} PirateSharedExposedData;

typedef struct WorldGridTransientLink {
    int unk_00;                 /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;         /* 0x0E */
    unsigned char grid;         /* 0x0F */
    Moby *owner;                /* 0x10 */
    void *previous;             /* 0x14 */
} WorldGridTransientLink;

typedef struct NavMeshUserData {
    int unk_00;                 /* 0x00 */
} NavMeshUserData;

typedef struct PirateSharedState {
    char pad_00[8];
    WorldGridTransientLink link;    /* 0x08 */
    NavMeshUserData navData;    /* 0x20 */
    PirateSharedExposedData shared; /* 0x24 */
    unsigned int targetIndex;   /* 0x34 */
    int controllerIndex;        /* 0x38 */
} PirateSharedState;

struct Moby {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[0x13];
    PirateSharedState *state;   /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
};

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];

extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(NavMeshUserData *data, VEC4 *pos);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate, Moby *moby, int type, void *data);
extern Moby *ENEMYTARGET_GetNextTarget__FPUi(unsigned int *index);
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy, Navigate *navigate, float radius, float height);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC4 *min, VEC4 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC4 *min, const VEC4 *max, unsigned int attributes);

static __inline__ int IsLarge(const VEC4 *min, const VEC4 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ unsigned int GetGridAttributes(const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
    unsigned int attributes = (base | 1) | (form->hit != 0 ? 0x80 : 0);

    if (form->unk_10 != 0)
        attributes |= 0x100;
    if (form->unk_14 != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if ((moby->flags >> 3) & 1)
        attributes |= 0x400;
    return attributes;
}

static __inline__ void InitLink(WorldGridTransientLink *link, Moby *owner)
{
    link->owner = owner;
    link->kind = 2;
    link->previous = 0;
    link->unk_00 = 0;
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, const VEC4 *min, const VEC4 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ void LinkToGrid(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC4 min, max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
}

int PirateShared_InitMoby__FP4MobyP23PirateSharedExposedData(Moby *self, PirateSharedExposedData *data)
{
    PirateSharedState *state = self->state;
    NavMeshUserData *navData = &state->navData;

    NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(navData, &self->pos);
    if (!Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(data->navigate, self, 1, navData))
        return 0;
    state->shared = *data;
    if (!ENEMYTARGET_GetNextTarget__FPUi(&state->targetIndex))
        return 0;
    state->controllerIndex = EnemyController_Add__FP4MobyT0P8Navigateff(data->controller, self, data->navigate, 0.5f, 1.0f);
    if (state->controllerIndex == 0xFF)
        return 0;
    InitLink(&state->link, self);
    LinkToGrid(&state->link, GetGridAttributes(self) | 0x1010);
    return 1;
}
