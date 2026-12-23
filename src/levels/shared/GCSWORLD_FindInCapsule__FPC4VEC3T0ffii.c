/* GCSWORLD_FindInCapsule__FPC4VEC3T0ffii -- 864 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the colliders whose spheres a capsule touches: the global list and the
 * lists of the grid cells the capsule crosses. Returns how many were found.
 */

extern float fabsf(float x);

typedef struct { float x, y, z; } VEC3;

typedef struct GCSWORLD_Collider {
    VEC3 center;                /* 0x00 */
    float radius;               /* 0x0C */
    int flags;                  /* 0x10 */
    void *object;               /* 0x14 */
} GCSWORLD_Collider;

typedef struct ColliderList {
    GCSWORLD_Collider *items;   /* 0x00 */
    int count;                  /* 0x04 */
} ColliderList;

/* The world: a grid of 8 rows by 16 columns of collider lists. */
typedef struct GCSWORLD {
    char pad_00[0x48];
    float toGrid[6];            /* 0x48, two rows of three */
    char pad_60[0x110];
    ColliderList *cells;        /* 0x170 */
    ColliderList global;        /* 0x174 */
    GCSWORLD_Collider **found;  /* 0x17C */
} GCSWORLD;

extern GCSWORLD g_gcs_world;

static __inline__ int MinI(int a, int b)
{
    return a < b ? a : b;
}

static __inline__ int MaxI(int a, int b)
{
    return a > b ? a : b;
}

static __inline__ float MinF(float a, float b)
{
    float diff = fabsf(b - a);
    float sum = a + b;

    return (sum - diff) * 0.5f;
}

static __inline__ float MaxF(float a, float b)
{
    float diff = fabsf(b - a);
    float sum = a + b;

    return (sum + diff) * 0.5f;
}

/* Squared distance from a point to a segment of a unit direction, both relative to the segment's middle. */
static __inline__ float SegmentDistanceSquared(float x, float y, float z, float dx, float dy, float dz, float half)
{
    float t = x * dx + y * dy + z * dz;
    float lower = t - half + fabsf(half + t);
    float s = (lower + 2.0f * half - fabsf(2.0f * half - lower)) * 0.25f;

    return s * s - 2.0f * t * s + (x * x + y * y + z * z);
}

static __inline__ float AlongX(const float *axes, float x, float y, float z)
{
    return x * axes[0] + y * axes[1] + z * axes[2];
}

static __inline__ float AlongZ(const float *axes, float x, float y, float z)
{
    return x * axes[3] + y * axes[4] + z * axes[5];
}

int GCSWORLD_FindInCapsule__FPC4VEC3T0ffii(const VEC3 *origin, const VEC3 *direction, float length, float radius, int mask, int value)
{
    ColliderList *list;
    ColliderList *cell;
    ColliderList *rowEnd;
    ColliderList *end;
    GCSWORLD_Collider **out;
    float ox, oy, oz;
    float dx, dy, dz;
    float ex, ey, ez;
    float mx, my, mz;
    const float *toGrid = g_gcs_world.toGrid;
    float half;
    float x0, x1, z0, z1;
    float minX, minZ, maxX, maxZ, margin;
    int col, row, lastCol, lastRow, cols, rows, skip;

    ox = origin->x;
    oy = origin->y;
    oz = origin->z;
    dx = direction->x;
    dy = direction->y;
    dz = direction->z;
    ex = ox + dx * length;
    ey = oy + dy * length;
    ez = oz + dz * length;
    x0 = AlongX(toGrid, ox, oy, oz);
    z0 = AlongZ(toGrid, ox, oy, oz);
    x1 = AlongX(toGrid, ex, ey, ez);
    z1 = AlongZ(toGrid, ex, ey, ez);
    minX = MinF(x0, x1);
    minZ = MinF(z0, z1);
    maxX = MaxF(x0, x1);
    maxZ = MaxF(z0, z1);
    margin = radius + 6.0f;
    col = (int)((minX - margin - -96.0f) * (1.0f / 12.0f));
    row = (int)((minZ - margin - -48.0f) * (1.0f / 12.0f));
    lastCol = (int)((maxX + margin - -96.0f) * (1.0f / 12.0f));
    lastRow = (int)((maxZ + margin - -48.0f) * (1.0f / 12.0f));
    col = MaxI(col, 0);
    row = MaxI(row, 0);
    lastCol = MinI(lastCol, 15);
    lastRow = MinI(lastRow, 7);
    rows = lastRow - row + 1;
    cols = lastCol - col + 1;
    if ((rows <= 0) | (cols <= 0)) {
        rows = 0;
        cols = 0;
    }
    half = length * 0.5f;
    mx = ox + half * dx;
    my = oy + half * dy;
    mz = oz + half * dz;
    out = g_gcs_world.found;
    end = g_gcs_world.cells + (row * 16 + col) + cols;
    rowEnd = end - 16;
    end = rowEnd + rows * 16;
    skip = 16 - cols;
    list = &g_gcs_world.global;
    cell = rowEnd;
    while (1) {
        GCSWORLD_Collider *item = list->items;
        GCSWORLD_Collider *last = item + list->count;

        for (; item != last; item++) {
            if ((item->flags & mask) == value) {
                float reach = item->radius + radius;

                if (SegmentDistanceSquared(item->center.x - mx, item->center.y - my, item->center.z - mz, dx, dy, dz, half) < reach * reach)
                    *out++ = item;
            }
        }
        if (cell == rowEnd) {
            if (cell == end)
                break;
            rowEnd = cell + 16;
            list = cell + skip;
            cell = list + 1;
        } else {
            list = cell;
            cell++;
        }
    }
    return out - g_gcs_world.found;
}
