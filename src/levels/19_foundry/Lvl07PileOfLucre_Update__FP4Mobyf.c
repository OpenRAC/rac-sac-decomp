/* Lvl07PileOfLucre_Update__FP4Mobyf -- 640 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Carries a pile of lucre along with the animation of its conveyor, refreshes its
 * entry in the dynamic world grid and removes it at the end of the way.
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
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
    unsigned char frame;            /* 0x78 */
} Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0xC];
    float floorHeight;              /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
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

static __inline__ void UnlinkTransient(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                       const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                   max, attributes);
}

static __inline__ void ReinsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                         const VEC3 *max, unsigned int attributes, int grid)
{
    UnlinkTransient(link);
    InsertTransient(link, min, max, attributes, grid);
}

/* Enters a moved object again: an owner without a collision box leaves the grid. */
static __inline__ void UpdateTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        ReinsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
    else
        UnlinkTransient(link);
}

typedef struct PileOfLucreState {
    WorldGridTransientLink link;    /* 0x00 */
    Moby *carrier;                  /* 0x18 */
    VEC3 travel;                    /* 0x1C */
    float lastFrame;                /* 0x28 */
    float travelled;                /* 0x2C */
} PileOfLucreState;

/* Advances a point along a direction. */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *direction, float scale)
{
    out->x += direction->x * scale;
    out->y += direction->y * scale;
    out->z += direction->z * scale;
}

void Lvl07PileOfLucre_Update__FP4Mobyf(Moby *self, float dt)
{
    PileOfLucreState *state = self->state;
    float frame;
    float step;

    if (state->carrier == 0)
        return;
    if (state->carrier->flags & 0x200000) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }
    frame = state->carrier->frame;
    if (frame == state->lastFrame)
        return;
    if (frame > state->lastFrame)
        step = (frame - state->lastFrame) * (1.0f / 128.0f);
    else
        step = (frame + 256.0f - state->lastFrame) * (1.0f / 128.0f);
    AddScaled((VEC3 *)&self->matrix.row[3], &state->travel, step);
    state->travelled += step;
    if (state->travelled > 34.0f) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }
    UpdateTransient(&state->link, GetCollisionAttributes(self) | 0x10);
    state->lastFrame = frame;
}
