/* COL_GetMeshGridRange__FPiN70PC13CollisionMeshPC4VEC3T9 -- 804 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts a box in world space into the cells of a three-dimensional grid.
 * It returns 0 when the box misses the grid; otherwise it clamps the two
 * corners to the grid and writes, for each axis, the first flat cell index,
 * the end index and the step, and returns 1.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/shared/LEVEL_01_113850.c.
 */

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Grid {
    char pad00[0x20];
    int nx;
    int ny;
    int nz;
    Vec3 cell;
    Vec3 origin;
    char pad40[0xC];
    Vec3 size;
} Grid;

static __inline__ void Sub(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ int *Min(int *a, int *b)
{
    return *a < *b ? a : b;
}

static __inline__ int *Clamp(int *v, int *lo, int *hi)
{
    return *v < *lo ? lo : (*hi < *v ? hi : v);
}

static __inline__ int MinValue(int a, int b)
{
    return *Min(&a, &b);
}

static __inline__ int ClampValue(int v, int lo, int hi)
{
    return *Clamp(&v, &lo, &hi);
}

int COL_GetMeshGridRange__FPiN70PC13CollisionMeshPC4VEC3T9(int *firstZ, int *endZ, int *stepZ, int *firstY, int *endY, int *stepY, int *firstX, int *endX, Grid *g, Vec3 *lo, Vec3 *hi)
{
    Vec3 a;
    Vec3 b;
    int x0;
    int y0;
    int z0;
    int x1;
    int y1;
    int z1;
    int row;
    int width;
    float cellX1;
    float cellY1;
    float cellZ1;
    float cellX0;
    float cellY0;
    float cellZ0;

    Sub(&a, lo, &g->origin);
    if (a.x > g->size.x || a.y > g->size.y || a.z > g->size.z)
        return 0;
    Sub(&b, hi, &g->origin);
    if (b.x < 0.0f || b.y < 0.0f || b.z < 0.0f)
        return 0;
    cellX1 = b.x / g->cell.x;
    cellY1 = b.y / g->cell.y;
    cellZ1 = b.z / g->cell.z;
    x1 = MinValue((int)cellX1, g->nx - 1);
    y1 = MinValue((int)cellY1, g->ny - 1);
    z1 = MinValue((int)cellZ1, g->nz - 1);
    cellX0 = a.x / g->cell.x;
    x0 = ClampValue((int)cellX0, 0, g->nx - 1);
    cellY0 = a.y / g->cell.y;
    y0 = ClampValue((int)cellY0, 0, g->ny - 1);
    cellZ0 = a.z / g->cell.z;
    z0 = ClampValue((int)cellZ0, 0, g->nz - 1);
    row = g->nx * g->ny;
    *firstZ = z0 * row;
    *endZ = z1 * row + row;
    *stepZ = row;
    width = g->nx;
    *firstY = y0 * width;
    *endY = y1 * width + width;
    *stepY = width;
    *firstX = x0;
    *endX = x1 + 1;
    return 1;
}
