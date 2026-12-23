/* GCSWORLD_FindInSphere__FPC4VEC3fii -- 572 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the colliders of the world that touch a sphere and whose masked flags
 * have the given value: the loose ones first, then those in the grid cells the
 * sphere can reach. Returns how many were found.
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

static __inline__ float AlongX(const GridAxes *axes, const VEC3 *v)
{
    return v->x * axes->x.x + v->y * axes->x.y + v->z * axes->x.z;
}

static __inline__ float AlongZ(const GridAxes *axes, const VEC3 *v)
{
    return v->x * axes->z.x + v->y * axes->z.y + v->z * axes->z.z;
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
    float cx = center->x;
    float cy = center->y;
    float cz = center->z;
    float x = AlongX(&g_gcs_world.axes, center);
    float z = AlongZ(&g_gcs_world.axes, center);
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
    skip = (16 - width) * (int)sizeof(ColliderList);
    end = rowEnd + height * 16;
    next = rowEnd;
    list = &g_gcs_world.loose;
    do {
        Collider *item = list->items;
        Collider *last = item + list->count;

        for (; item != last; item++) {
            if ((item->flags & mask) == value) {
                float dx = item->center.x - cx;
                float dy = item->center.y - cy;
                float dz = item->center.z - cz;
                float range = radius + item->radius;

                if (dx * dx + dy * dy + dz * dz < range * range) {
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

int GCSWORLD_FindInSphere__FPC4VEC3fii(const VEC3 *center, float radius, int mask, int value)
{
    return Collect(center, radius, mask, value) - g_gcs_world.found;
}
