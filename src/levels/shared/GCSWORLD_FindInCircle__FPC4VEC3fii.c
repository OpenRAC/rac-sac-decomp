/* GCSWORLD_FindInCircle__FPC4VEC3fii -- 600 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the colliders of the world that touch a circle in the ground plane
 * and whose masked flags have the given value: the loose ones first, then those
 * in the grid cells the circle can reach. Returns how many were found.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Collider {
    VEC3 center;                /* 0x00 */
    float radius;               /* 0x0C */
    int flags;                  /* 0x10 */
    void *object;               /* 0x14 */
} Collider;

typedef struct ColliderList {
    Collider *items;            /* 0x00 */
    int count;                  /* 0x04 */
} ColliderList;

typedef struct GridAxes {
    VEC3 x;                     /* 0x00 */
    VEC3 z;                     /* 0x0C */
} GridAxes;

typedef struct GcsWorld {
    char pad_000[0x48];
    GridAxes axes;              /* 0x048 */
    char pad_060[0x110];
    ColliderList *cells;        /* 0x170: 16 cells in each row */
    ColliderList loose;         /* 0x174 */
    Collider **found;           /* 0x17C */
} GcsWorld;

extern GcsWorld g_gcs_world;

static __inline__ int Max(int a, int b)
{
    return a > b ? a : b;
}

static __inline__ int Min(int a, int b)
{
    return a < b ? a : b;
}

/* Fills the list of found colliders and returns its end. */
static __inline__ Collider **Collect(const VEC3 *center, float radius, int mask, int value)
{
    Collider **out;
    ColliderList *list;
    ColliderList *next;
    ColliderList *rowEnd;
    ColliderList *end;
    int skip;                   /* bytes from the end of a row to the next */
    int minX, minZ, maxX, maxZ;
    int width, height;
    const GridAxes *axes = &g_gcs_world.axes;
    float axx = axes->x.x;
    float axy = axes->x.y;
    float axz = axes->x.z;
    float azx = axes->z.x;
    float azy = axes->z.y;
    float azz = axes->z.z;
    float x = center->x * axx + center->y * axy + center->z * axz;
    float z = center->x * azx + center->y * azy + center->z * azz;
    float reach = radius + 6.0f;

    minX = (int)((x - reach - -96.0f) * (1.0f / 12.0f));
    minZ = (int)((z - reach - -48.0f) * (1.0f / 12.0f));
    maxX = (int)((x + reach - -96.0f) * (1.0f / 12.0f));
    maxZ = (int)((z + reach - -48.0f) * (1.0f / 12.0f));
    minX = Max(minX, 0);
    minZ = Max(minZ, 0);
    maxX = Min(maxX, 15);
    maxZ = Min(maxZ, 7);
    width = maxX - minX + 1;
    height = maxZ - minZ + 1;
    if ((height <= 0) | (width <= 0)) {
        height = 0;
        width = 0;
    }

    out = g_gcs_world.found;
    rowEnd = g_gcs_world.cells + (minZ * 16 + minX) + width - 16;
    skip = (16 - width) * sizeof(ColliderList);
    end = rowEnd + height * 16;
    next = rowEnd;
    list = &g_gcs_world.loose;
    do {
        Collider *item = list->items;
        Collider *last = item + list->count;

        for (; item != last; item++) {
            if ((item->flags & mask) == value) {
                float dx = (item->center.x * axx + item->center.y * axy + item->center.z * axz) - x;
                float dz = (item->center.x * azx + item->center.y * azy + item->center.z * azz) - z;
                float range = radius + item->radius;

                if (dx * dx + dz * dz < range * range) {
                    *out++ = item;
                }
            }
        }
        if (next == rowEnd) {
            if (next == end) {
                return out;
            }
            rowEnd = next + 16;
            list = (ColliderList *)((char *)next + skip);
            next = list + 1;
        } else {
            list = next;
            next++;
        }
    } while (1);
}

int GCSWORLD_FindInCircle__FPC4VEC3fii(const VEC3 *center, float radius, int mask, int value)
{
    return Collect(center, radius, mask, value) - g_gcs_world.found;
}
