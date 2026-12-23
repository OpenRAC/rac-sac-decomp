/* WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i -- 740 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts a moving object's link at the head of the chain of the cell that holds
 * the centre of its box, and stores the box packed relative to that cell.
 * Nothing is linked when the box lies outside the grid.
 */

extern float floorf(float x);
extern float ceilf(float x);

typedef struct {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct {
    unsigned short cell; /* 0x0 : index of the bounded entry */
    unsigned char kind;  /* 0x2 */
    unsigned char grid;  /* 0x3 */
    const void *owner;   /* 0x4 */
} WorldGridIntersectResult;

/* Packed bounds: x in bits 0-9, z in bits 10-19, y in bits 20-31. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;      /* 0x00 */
    unsigned int lo;                          /* 0x04 */
    unsigned int hi;                          /* 0x08 */
    unsigned short flags;                     /* 0x0C */
    unsigned char kind;                       /* 0x0E */
    unsigned char grid;                       /* 0x0F */
    const void *owner;                        /* 0x10 */
    struct WorldGridTransientLink **previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct {
    unsigned int lo;                  /* 0x0 */
    unsigned int hi;                  /* 0x4 */
    unsigned short flags;             /* 0x8 */
    unsigned short cell;              /* 0xA */
    WorldGridIntersectResult *result; /* 0xC */
} WorldGridBoundedEntry;

typedef struct {
    WorldGridTransientLink *links; /* 0x0 */
    unsigned short start;          /* 0x4 */
    unsigned short count;          /* 0x6 */
} WorldGridCell;

typedef struct {
    int cols;                       /* 0x00 */
    int rows;                       /* 0x04 */
    VEC3 origin;                    /* 0x08 */
    char pad_14[0x24 - 0x14];
    float height;                   /* 0x24 */
    char pad_28[0x3C - 0x28];
    float centerScaleX;             /* 0x3C */
    float centerScaleZ;             /* 0x40 */
    VEC3 fineScale;                 /* 0x44 */
    char pad_50[0x60 - 0x50];
    WorldGridCell *cells;           /* 0x60 */
    WorldGridBoundedEntry *entries; /* 0x64 */
} WorldGrid;

static __inline__ int Max(int a, int b)
{
    return a > b ? a : b;
}

static __inline__ int Min(int a, int b)
{
    return a >= b ? b : a;
}

/* Finds the cell that holds the centre of a box and packs the box relative to it. */
static __inline__ unsigned char Quantize(const WorldGrid *grid, const VEC3 *min, const VEC3 *max,
                                         int *cell, unsigned int *lo, unsigned int *hi)
{
    float minX = min->x - grid->origin.x;
    float minY = min->y - grid->origin.y;
    float minZ = min->z - grid->origin.z;
    float maxX = max->x - grid->origin.x;
    float maxY = max->y - grid->origin.y;
    float maxZ = max->z - grid->origin.z;
    int cols;
    int cellX;
    int cellZ;
    int baseX;
    int baseZ;
    int x0;
    int y0;
    int z0;
    int x1;
    int y1;
    int z1;
    float scaleX;
    float scaleY;
    float scaleZ;

    if (minY >= grid->height || maxY <= 0.0f)
        return 0;
    cellX = (int)floorf((minX + maxX) * grid->centerScaleX);
    cellZ = (int)floorf((minZ + maxZ) * grid->centerScaleZ);
    cols = grid->cols;
    if ((cellX < 0) | (cellX > cols - 1) | (cellZ < 0) | (cellZ > grid->rows - 1))
        return 0;
    baseX = cellX * 512 - 256;
    baseZ = cellZ * 512 - 256;
    scaleX = grid->fineScale.x;
    scaleY = grid->fineScale.y;
    scaleZ = grid->fineScale.z;
    x0 = Max((int)floorf(minX * scaleX) - baseX, 0);
    y0 = Max((int)floorf(minY * scaleY), 0);
    z0 = Max((int)floorf(minZ * scaleZ) - baseZ, 0);
    x1 = Min((int)ceilf(maxX * scaleX) - baseX, 0x3FF);
    y1 = Min((int)ceilf(maxY * scaleY), 0xFFF);
    z1 = Min((int)ceilf(maxZ * scaleZ) - baseZ, 0x3FF);
    *cell = cellX + cellZ * cols;
    *lo = x0 | (y0 << 20) | (z0 << 10);
    *hi = x1 | (y1 << 20) | (z1 << 10);
    return 1;
}

void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, int flags)
{
    int index;

    if (Quantize(grid, min, max, &index, &link->lo, &link->hi)) {
        WorldGridCell *cell = &grid->cells[index];

        link->flags = flags;
        link->next = cell->links;
        link->previous = &cell->links;
        if (cell->links != 0)
            cell->links->previous = &link->next;
        cell->links = link;
    }
}
