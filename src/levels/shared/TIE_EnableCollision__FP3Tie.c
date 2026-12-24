/* TIE_EnableCollision__FP3Tie -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a tie to the collision grid that fits its size; a tie that belongs to a
 * breakable is first detached from it and handed back afterwards.
 *
 * In the breakable case the handle, already known to be 0xFFFF, is set to 0xFFFF
 * again; the retail code does the same.
 */

typedef struct Moby Moby;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

typedef struct {
    unsigned short handle;    /* 0x00 */
    unsigned char kind;       /* 0x02 */
    unsigned char grid;       /* 0x03 */
    void *owner;              /* 0x04 */
} GridLink;

typedef struct {
    char pad_00[0x54];
    GridLink link;            /* 0x54 */
    char pad_5C[5];
    unsigned char flags;      /* 0x61 */
} Tie;

extern WorldGrid G_dynaGrid[];
extern Moby *TIE_GetBreakable__FP3Tie(Tie *tie);
extern int TIE_GetCollisionAABB__FP4VEC3T0PC3Tie(VEC4 *min, VEC4 *max, const Tie *tie);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, GridLink *link,
                                                                             const VEC4 *min, const VEC4 *max,
                                                                             unsigned int attributes);
extern void BREAKABLE_TurnTieCollisionIntoBreakable__FP3TieP4Moby(Tie *tie, Moby *breakable);

static __inline__ int IsLarge(VEC4 *min, VEC4 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddToGrid(GridLink *link, VEC4 *min, VEC4 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ void AddCollision(GridLink *link, unsigned int attributes)
{
    VEC4 min;
    VEC4 max;

    if (TIE_GetCollisionAABB__FP4VEC3T0PC3Tie(&min, &max, link->owner)) {
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
    }
}

static __inline__ int IsFree(GridLink *link)
{
    return link->handle == 0xFFFF;
}

void TIE_EnableCollision__FP3Tie(Tie *self)
{
    GridLink *link = &self->link;

    if (IsFree(link)) {
        if (self->link.kind == 2) {
            Moby *breakable = TIE_GetBreakable__FP3Tie(self);

            link->kind = 3;
            link->owner = self;
            link->handle = 0xFFFF;
            AddCollision(link, 0x4202 | ((~self->flags & 1) << 5));
            BREAKABLE_TurnTieCollisionIntoBreakable__FP3TieP4Moby(self, breakable);
        } else {
            AddCollision(link, 0x4202 | ((~self->flags & 1) << 5));
        }
    }
}
