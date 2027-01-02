/* CrateAmmoVehicle_Update__FP4Mobyf -- 752 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Keeps an ammo crate of the vehicle levels alive: hides it while its section is not in play,
 * otherwise lets the crate settle on the floor or fall and enters it again into the world grid.
 */

typedef unsigned int u32;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    int f00;                                /* 0x00 */
    int hasBounds;                          /* 0x04 */
    int f08;                                /* 0x08 */
    int solidMesh;                          /* 0x0C */
    int blocksPlayer;                       /* 0x10 */
    int blocksCamera;                       /* 0x14 */
    struct MobyModel *model;                /* 0x18 */
    char pad_1C[4];
    u32 animLibrary;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

struct Moby;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[8];
    int numMobies;                          /* 0x10 */
    char pad_14[0xC];
    struct Moby *mobies;                    /* 0x20 */
    char pad_24[0xC];
    u32 id;                                 /* 0x30 */
    char pad_34[0x14];
    unsigned char numForms;                 /* 0x48 */
    char pad_49[2];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char b47;                      /* 0x47 */
    struct AnimPose *pose;                  /* 0x48 */
    void *object;                           /* 0x4C */
    char pad_50[4];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    u32 door;                               /* 0x5C */
    char pad_60[4];
    int flags;                              /* 0x64 */
    char pad_68[4];
    u32 color;                              /* 0x6C */
    float timer;                            /* 0x70 */
    unsigned short drawFlags;               /* 0x74 */
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
    unsigned int classFlags;                /* 0x78: the top byte is the draw group */
} Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[8];
    unsigned short attributes;              /* 0x0C */
    unsigned char kind;                     /* 0x0E */
    unsigned char grid;                     /* 0x0F */
    const Moby *owner;                      /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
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
    return GetFormAttributes(moby, ((u32)moby->flags >> 3) & 1);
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

static __inline__ void UnlinkTransient(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

static __inline__ void MoveInserted(WorldGridTransientLink *link, const VEC3 *min,
                                    const VEC3 *max, unsigned int attributes, int grid)
{
    UnlinkTransient(link);
    InsertTransient(link, min, max, attributes, grid);
}

/* Enters the entry again after its owner has moved. */
static __inline__ void MoveTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        MoveInserted(link, &min, &max, attributes, SelectGrid(&min, &max));
    else
        UnlinkTransient(link);
}

#define POS(m) ((VEC3 *)&(m)->matrix.pos)
#define LEFT(m) ((VEC3 *)&(m)->matrix.left)
#define UP(m) ((VEC3 *)&(m)->matrix.up)
#define FORWARD(m) ((VEC3 *)&(m)->matrix.forward)

static __inline__ void CopyMatrix(MATRIX4 *dst, const MATRIX4 *src)
{
    u128 r0 = *(const u128 *)&src->left;
    u128 r1 = *(const u128 *)&src->up;
    u128 r2 = *(const u128 *)&src->forward;
    u128 r3 = *(const u128 *)&src->pos;

    *(u128 *)&dst->left = r0;
    *(u128 *)&dst->up = r1;
    *(u128 *)&dst->forward = r2;
    *(u128 *)&dst->pos = r3;
}

extern int VehicleSection_IsGroupCollidable__Fi(int group);
extern void MOBY_Reset__FP4Moby(Moby *moby);
extern int VehicleSection_ClampToFloor__FP4VEC3fT0Pi(VEC3 *pos, float height, VEC3 *normal, int *group);
extern void GU_Fall__FP4VEC3fT0fii(VEC3 *pos, float radius, VEC3 *velocity, float dt, int mask, int flags);

typedef struct CrateAmmoVehicleVars {
    WorldGridTransientLink link;            /* 0x00 */
    VEC3 velocity;                          /* 0x18 */
} CrateAmmoVehicleVars;

static __inline__ int GetGroup(const Moby *moby)
{
    return ((const unsigned char *)&moby->classFlags)[3];
}

/* Attributes a crate has in the world grid. */
static __inline__ unsigned int GetCrateAttributes(const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int attributes = base | 0x81;

    if (form->solidMesh == 0)
        attributes = plain;
    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if (((u32)moby->flags >> 3) & 1)
        attributes |= 0x400;
    return attributes;
}

void CrateAmmoVehicle_Update__FP4Mobyf(Moby *self, float dt)
{
    CrateAmmoVehicleVars *vars = self->state;
    unsigned int attributes = GetCrateAttributes(self);

    int inPlay = VehicleSection_IsGroupCollidable__Fi(GetGroup(self));

    if (inPlay)
        self->flags &= ~0x20;
    if (!inPlay) {
        self->flags |= 0x20;
        if (self->mode == 3) {
            MOBY_Reset__FP4Moby(self);
            return;
        }
        attributes |= 8;
        vars->link.attributes = attributes;
        return;
    }
    if (self->mode == 3) {
        vars->link.attributes = attributes | 8;
        self->flags |= 0x20;
        return;
    }
    vars->link.attributes = attributes;
    if (self->mode == 0) {
        self->mode = 1;
    } else if (self->mode == 1) {
        vars->link.attributes = attributes | 8;
        if (!VehicleSection_ClampToFloor__FP4VEC3fT0Pi(POS(self), 0.2f, 0, 0)) {
            GU_Fall__FP4VEC3fT0fii(POS(self), 1.0f, &vars->velocity, 9.8f * (1.0f / 25.0f) * (1.0f / 25.0f), 0x38, 0);
            MoveTransient(&vars->link, GetCollisionAttributes(self));
        }
        vars->link.attributes &= ~8;
    }
}
