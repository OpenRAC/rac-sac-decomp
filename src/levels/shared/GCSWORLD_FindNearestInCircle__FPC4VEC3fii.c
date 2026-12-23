/* GCSWORLD_FindNearestInCircle__FPC4VEC3fii -- 564 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Searches the grid cells around a point for the entry that matches the flags
 * and lies nearest to it in the plane of the grid.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct GridEntry {
    VEC3 center;                /* 0x00 */
    float radius;               /* 0x0C */
    int flags;                  /* 0x10 */
    void *object;               /* 0x14 */
} GridEntry;

typedef struct GridCell {
    GridEntry *entries;         /* 0x0 */
    int count;                  /* 0x4 */
} GridCell;

typedef struct GridSpace {
    float rows[2][3];           /* 0x000 */
    char pad_018[0x110];
    GridCell *cells;            /* 0x128 */
    GridCell overflow;          /* 0x12C */
} GridSpace;

extern GridSpace D_L24_003A3078;

static __inline__ int Max(int a, int b)
{
    return a > b ? a : b;
}

static __inline__ int Min(int a, int b)
{
    return a < b ? a : b;
}

GridEntry *GCSWORLD_FindNearestInCircle__FPC4VEC3fii(const VEC3 *point, float range, int mask, int value)
{
    float xx = D_L24_003A3078.rows[0][0];
    float xy = D_L24_003A3078.rows[0][1];
    float xz = D_L24_003A3078.rows[0][2];
    float yx = D_L24_003A3078.rows[1][0];
    float yy = D_L24_003A3078.rows[1][1];
    float yz = D_L24_003A3078.rows[1][2];
    float x = point->x * xx + point->y * xy + point->z * xz;
    float y = point->x * yx + point->y * yy + point->z * yz;
    float reach = range + 6.0f;
    int left = (int)((x - reach - -96.0f) * (1.0f / 12.0f));
    int top = (int)((y - reach - -48.0f) * (1.0f / 12.0f));
    int right = (int)((x + reach - -96.0f) * (1.0f / 12.0f));
    int bottom = (int)((y + reach - -48.0f) * (1.0f / 12.0f));
    int width;
    int height;
    GridCell *current;
    GridCell *rowEnd;
    GridCell *last;
    GridCell *cell;
    GridEntry *nearest;
    float best;
    int skip;
    int columns = 16;

    left = Max(left, 0);
    top = Max(top, 0);
    right = Min(right, 15);
    bottom = Min(bottom, 7);
    width = right - left + 1;
    height = bottom - top + 1;
    if ((height <= 0) | (width <= 0)) {
        height = 0;
        width = 0;
    }
    rowEnd = D_L24_003A3078.cells + (top * columns + left) + width - columns;
    skip = columns - width;
    last = rowEnd + height * columns;
    best = range * range;
    nearest = 0;
    cell = &D_L24_003A3078.overflow;
    current = rowEnd;
    for (;;) {
        GridEntry *entry = cell->entries;
        GridEntry *end = entry + cell->count;

        for (; entry != end; entry++) {
            if ((entry->flags & mask) == value) {
                float dx = (entry->center.x * xx + entry->center.y * xy + entry->center.z * xz) - x;
                float dy = (entry->center.x * yx + entry->center.y * yy + entry->center.z * yz) - y;
                float distance = dx * dx + dy * dy;

                if (distance < best) {
                    best = distance;
                    nearest = entry;
                }
            }
        }
        if (current == rowEnd) {
            if (current == last)
                return nearest;
            rowEnd = current + 16;
            cell = current + skip;
            current = cell + 1;
        } else {
            cell = current;
            current++;
        }
    }
}
