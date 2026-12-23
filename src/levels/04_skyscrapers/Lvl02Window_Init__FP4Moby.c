/* Lvl02Window_Init__FP4Moby -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the window's two moby links and enters the window in the dynamic
 * world grid.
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

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    int unk_68;                     /* 0x68 */
    unsigned int color;             /* 0x6C */
    char pad_70[6];
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

/* A moby's entry in the dynamic world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short handle;          /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct WindowParams {
    MobyLink links[2];              /* 0x00 */
} WindowParams;

typedef struct WindowState {
    WorldGridIntersectResult entry; /* 0x00 */
} WindowState;

extern WorldGrid G_dynaGrid[];
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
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

static __inline__ void Insert(WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
                              unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

static __inline__ void InitEntry(WorldGridIntersectResult *link, const Moby *owner)
{
    link->kind = 2;
    link->handle = 0xFFFF;
    link->owner = owner;
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddEntry(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        Insert(link, &min, &max, attributes, SelectGrid(&min, &max));
}

int Lvl02Window_Init__FP4Moby(Moby *self)
{
    WindowState *state = self->state;
    WindowParams *params = self->params;
    unsigned int i;

    for (i = 0; i < 2; i++)
        MOBY_InitMobyLink__FP8MobyLinkb(&params->links[i], 0);

    InitEntry(&state->entry, self);
    AddEntry(&state->entry, GetCollisionAttributes(self) | 0x10);
    return 1;
}
