/* func_L01_119078 -- 868 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the crates of a troupe fall after a change: takes the crates that no longer take part
 * in collisions out of the grid of moving objects, drops every other crate onto what lies
 * below it, links it to the crate it rests on, and updates the grid for it and for all the
 * crates stacked on it.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct GridEntry {
    unsigned short index;       /* 0x00 */
    unsigned char kind;         /* 0x02 */
    unsigned char grid;         /* 0x03 */
} GridEntry;

typedef struct Moby Moby;

struct Moby {
    VEC4 axisX;                 /* 0x00 */
    VEC4 axisY;                 /* 0x10 */
    VEC4 axisZ;                 /* 0x20 */
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x1C];
    GridEntry *entry;           /* 0x58 */
    char pad_5C[8];
    int flags;                  /* 0x64 */
    Moby *above;                /* 0x68 */
    char pad_6C[0xC];
    unsigned char bits;         /* 0x78 */
    char pad_79[7];
};

extern WorldGrid G_dynaGrid[];
extern const VEC3 G_CrateCollScale;
extern Moby *func_L01_118E70(float *drop, Moby *moby);

extern void GetAABBFromOBBLocal__FP4VEC3PC4VEC3N31(VEC3 *out, const VEC3 *size, const VEC3 *x, const VEC3 *y,
    const VEC3 *z);

extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);

extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, GridEntry *entry,
    const VEC3 *min, const VEC3 *max, int attributes);

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, const VEC3 *dir, float scale)
{
    out->x = v->x + dir->x * scale;
    out->y = v->y + dir->y * scale;
    out->z = v->z + dir->z * scale;
}

static __inline__ void RemoveFrom(WorldGrid *grid, GridEntry *entry)
{
    if (entry->index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, entry->index);
        entry->index = 0xFFFF;
    }
}

static __inline__ void RemoveEntry(GridEntry *entry)
{
    RemoveFrom(&G_dynaGrid[entry->grid], entry);
}

static __inline__ void AddEntry(GridEntry *entry, const VEC3 *min, const VEC3 *max, int attributes)
{
    entry->grid = 0;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(G_dynaGrid, entry, min, max, attributes);
}

static __inline__ void GetBox(const Moby *moby, VEC3 *min, VEC3 *max)
{
    VEC3 half;
    VEC3 centre;

    GetAABBFromOBBLocal__FP4VEC3PC4VEC3N31(&half, &G_CrateCollScale, (const VEC3 *)&moby->axisX,
        (const VEC3 *)&moby->axisY, (const VEC3 *)&moby->axisZ);
    AddScaled(&centre, &moby->pos, (const VEC3 *)&moby->axisY, -0.5f);
    Subtract(min, &centre, &half);
    Add(max, &centre, &half);
}

/* A crate that is there, does not move and takes part in collisions. */
static __inline__ int IsActive(const Moby *moby)
{
    return (((moby->flags & 0x2F) ^ 1) | (moby->bits & 0x18)) == 0;
}

void func_L01_119078(Moby *mobys, int numMobys)
{
    Moby *moby;
    Moby *end;
    Moby *crate;
    Moby *last;
    Moby *next;

    for (moby = mobys, end = moby + numMobys; moby != end; moby++) {
        if (!IsActive(moby))
            RemoveEntry(moby->entry);
    }
    for (crate = mobys, last = crate + numMobys; crate != last; crate = next) {
        next = crate + 1;
        if (IsActive(crate)) {
            VEC3 min;
            VEC3 max;
            float drop;
            GridEntry *entry;
            Moby *below = func_L01_118E70(&drop, crate);

            if (below != 0) {
                below->above = crate;
                crate->bits |= 1;
            }
            crate->pos.y += drop;
            GetBox(crate, &min, &max);
            entry = crate->entry;
            RemoveEntry(entry);
            AddEntry(entry, &min, &max, 0x181);
            for (crate = crate->above; crate != 0; crate = crate->above) {
                VEC3 min;
                VEC3 max;
                GridEntry *entry;

                crate->pos.y += drop;
                GetBox(crate, &min, &max);
                entry = crate->entry;
                RemoveEntry(entry);
                AddEntry(entry, &min, &max, 0x181);
            }
        }
    }
}
