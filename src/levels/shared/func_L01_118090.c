/* func_L01_118090 -- 1172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a grid over the enabled items: finds their horizontal bounds, divides
 * them into cells about as large as the margin, counts the items within the
 * margin of each cell, and stores one start index per cell and the list of the
 * item indices in the grid, with its origin, cell sizes and their inverses.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/CORE/behaviors/CrateShared/LEVEL_01_1CB100.c.
 */

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Item {
    char pad_00[0x30];
    Vec4 pos; /* 0x30 */
    char pad_40[0x24];
    unsigned int flags; /* 0x64 */
    char pad_68[0x18];
} Item;

typedef struct Grid {
    unsigned short *starts; /* 0x00 */
    unsigned char *list;    /* 0x04 */
    int nx;                 /* 0x08 */
    int nz;                 /* 0x0C */
    float minX;             /* 0x10 */
    float minZ;             /* 0x14 */
    float cellX;            /* 0x18 */
    float cellZ;            /* 0x1C */
    float invX;             /* 0x20 */
    float invZ;             /* 0x24 */
} Grid;

extern float ceilf(float x);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

static __inline__ void *Alloc(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16) : 0;
}

static __inline__ float *Max(float *a, float *b)
{
    return *b < *a ? a : b;
}

static __inline__ float MaxValue(float a, float b)
{
    return *Max(&a, &b);
}

void func_L01_118090(Grid *grid, Item *items, int count, float margin)
{
    float minX;
    float minZ;
    float maxX;
    float maxZ;
    float sizeX;
    float sizeZ;
    float cellX;
    float cellZ;
    float inv;
    float x;
    float z;
    float edgeX;
    float edgeZ;
    float x0;
    float x1;
    float z0;
    float z1;
    Item *o;
    Item *end;
    Item *member;
    Item *lastMember;
    Item *entry;
    Item *lastEntry;
    unsigned short *starts;
    unsigned short *size;
    unsigned short *start;
    unsigned char *list;
    unsigned char *out;
    int nx;
    int nz;
    int i;
    int j;
    int n;
    int total;
    int col;
    int cells;

    minX = 1.0e30f;
    minZ = 1.0e30f;
    maxX = -1.0e30f;
    maxZ = -1.0e30f;
    n = 0;
    end = items + count;
    for (o = items; o != end; o++) {
        if (o->flags & 1) {
            x = o->pos.x;
            z = o->pos.z;
            if (x < minX)
                minX = x;
            if (z < minZ)
                minZ = z;
            if (x > maxX)
                maxX = x;
            if (z > maxZ)
                maxZ = z;
            n++;
        }
    }
    if (n != 0) {
        sizeX = MaxValue(maxX - minX, 1.0f);
        sizeZ = MaxValue(maxZ - minZ, 1.0f);
    } else {
        sizeX = sizeZ = 1.0f;
    }
    inv = 1.0f / margin;
    nx = (int)ceilf(sizeX * inv);
    nz = (int)ceilf(sizeZ * inv);
    cellX = sizeX * (1.0f / (float)nx);
    cellZ = sizeZ * (1.0f / (float)nz);
    cells = nx * nz + 1;
    starts = (unsigned short *)Alloc(cells * sizeof(unsigned short));
    total = 0;
    size = starts;
    for (j = 0; j != nz; j++) {
        edgeZ = minZ + (float)j * cellZ;
        z0 = edgeZ - margin;
        edgeZ = edgeZ + cellZ;
        z1 = edgeZ + margin;
        for (i = 0; i != nx; i++) {
            edgeX = minX + (float)i * cellX;
            x0 = edgeX - margin;
            edgeX = edgeX + cellX;
            x1 = edgeX + margin;
            n = 0;
            lastMember = items + count;
            for (member = items; member != lastMember; member++) {
                if (member->flags & 1) {
                    x = member->pos.x;
                    z = member->pos.z;
                    if (x >= x0 && x <= x1 && z >= z0 && z <= z1)
                        n++;
                }
            }
            *size++ = n;
            total += n;
        }
    }
    list = (unsigned char *)Alloc(total + 1);
    out = list;
    start = starts;
    for (j = 0; j != nz; j++) {
        edgeZ = minZ + (float)j * cellZ;
        z0 = edgeZ - margin;
        edgeZ = edgeZ + cellZ;
        z1 = edgeZ + margin;
        for (col = 0; col != nx; col++, start++) {
            edgeX = minX + (float)col * cellX;
            x0 = edgeX - margin;
            edgeX = edgeX + cellX;
            x1 = edgeX + margin;
            *start = out - list;
            entry = items;
            for (lastEntry = entry + count; entry != lastEntry; entry++) {
                if (entry->flags & 1) {
                    x = entry->pos.x;
                    z = entry->pos.z;
                    if (x >= x0 && x <= x1 && z >= z0 && z <= z1)
                        *out++ = entry - items;
                }
            }
        }
    }
    *start = out - list;
    grid->starts = starts;
    grid->list = list;
    grid->nx = nx;
    grid->nz = nz;
    grid->minX = minX;
    grid->minZ = minZ;
    grid->cellX = cellX;
    grid->cellZ = cellZ;
    grid->invX = 1.0f / cellX;
    grid->invZ = 1.0f / cellZ;
}
