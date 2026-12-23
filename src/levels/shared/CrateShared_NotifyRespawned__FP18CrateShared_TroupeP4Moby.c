/* CrateShared_NotifyRespawned__FP18CrateShared_TroupeP4Moby -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts a respawned crate back into its troupe and into the dynamic grid.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct Moby;

/* The place of an object in the bounded entries of a grid. */
typedef struct WorldGridIntersectResult {
    unsigned short index;           /* 0x00, 0xFFFF when it is in no grid */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    struct Moby *owner;             /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct CrateShared_Troupe {
    char pad_00[0x38];
    int unk_38;                     /* 0x38 */
} CrateShared_Troupe;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    char pad_0C[4];
    VEC3 up;                        /* 0x10 */
    char pad_1C[4];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    char pad_40[0x18];
    WorldGridIntersectResult *entry; /* 0x58 */
} Moby;

extern unsigned char D_L01_003B18F1;
extern WorldGrid G_dynaGrid[];
extern const VEC3 G_CrateCollScale;

extern void func_L01_11B0A8(CrateShared_Troupe *troupe);
extern void func_L01_1189B8(Moby *moby);
extern void GetAABBFromOBBLocal__FP4VEC3PC4VEC3N31(VEC3 *out, const VEC3 *scale, const VEC3 *right, const VEC3 *up, const VEC3 *forward);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *entry, const VEC3 *min, const VEC3 *max, int attributes);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddEntry(WorldGridIntersectResult *entry, const VEC3 *min, const VEC3 *max, int attributes)
{
    entry->grid = 0;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[0], entry, min, max, attributes);
}

/* Half size of the axis-aligned box around a crate with the given axes. */
static __inline__ void GetExtent(VEC3 *out, const VEC3 *right, const VEC3 *up, const VEC3 *forward)
{
    GetAABBFromOBBLocal__FP4VEC3PC4VEC3N31(out, &G_CrateCollScale, right, up, forward);
}

/* Axis-aligned box around a crate. */
static __inline__ void GetBox(const Moby *moby, VEC3 *min, VEC3 *max)
{
    VEC3 half;
    VEC3 centre;

    GetExtent(&half, &moby->right, &moby->up, &moby->forward);
    AddScaled(&centre, &moby->pos, &moby->up, -0.5f);
    Sub(min, &centre, &half);
    Add(max, &centre, &half);
}

void CrateShared_NotifyRespawned__FP18CrateShared_TroupeP4Moby(CrateShared_Troupe *self, Moby *moby)
{
    VEC3 min;
    VEC3 max;

    if (!D_L01_003B18F1) {
        return;
    }
    self->unk_38 = -1;
    func_L01_11B0A8(self);
    func_L01_1189B8(moby);
    GetBox(moby, &min, &max);
    AddEntry(moby->entry, &min, &max, 0x181);
}
