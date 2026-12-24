/* GCSWORLD_FindInRay__FPC4VEC3T0fii -- 848 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lists the items of the world grid whose sphere is crossed by a ray and
 * whose flags match, and returns their number.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_133658.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    VEC3 center;
    float radius;
    int flags;
    int unk_14;
} Item;

typedef struct {
    Item *items;
    int count;
} Cell;

typedef struct {
    VEC3 x;
    VEC3 z;
} Axes;

typedef struct {
    char pad_000[0x48];
    Axes axes;
    char pad_060[0x110];
    Cell *cells;
    Cell global;
    Item **found;
} GCSWorld;

extern GCSWorld g_gcs_world;
extern float fabsf(float x);

static __inline__ int Max(int a, int b)
{
    return a > b ? a : b;
}

static __inline__ int Min(int a, int b)
{
    return a < b ? a : b;
}

static __inline__ float ProjectX(float x, float y, float z, Axes *axes)
{
    return x * axes->x.x + y * axes->x.y + z * axes->x.z;
}

static __inline__ float ProjectZ(float x, float y, float z, Axes *axes)
{
    return x * axes->z.x + y * axes->z.y + z * axes->z.z;
}

static __inline__ float Clamp(float value, float limit)
{
    float low;

    low = (value - limit) + fabsf(limit + value);
    return ((low + (limit + limit)) - fabsf((limit + limit) - low)) * 0.25f;
}

int GCSWORLD_FindInRay__FPC4VEC3T0fii(const VEC3 *start, const VEC3 *direction, float length, int mask, int value)
{
    float px;
    float py;
    float pz;
    float dx;
    float dy;
    float dz;
    float ex;
    float ey;
    float ez;
    float ax;
    float az;
    float bx;
    float bz;
    float span_x;
    float span_z;
    float reach;
    float half;
    float cx;
    float cy;
    float cz;
    int left;
    int top;
    int right;
    int bottom;
    int columns;
    int rows;
    int skip;
    Cell *cell;
    Cell *next;
    Cell *row_end;
    Cell *last;
    Item **out;
    Item *item;
    Item *end;

    px = start->x;
    py = start->y;
    pz = start->z;
    dx = direction->x;
    dy = direction->y;
    dz = direction->z;
    ex = px + dx * length;
    ey = py + dy * length;
    ez = pz + dz * length;
    ax = ProjectX(px, py, pz, &g_gcs_world.axes);
    az = ProjectZ(px, py, pz, &g_gcs_world.axes);
    bx = ProjectX(ex, ey, ez, &g_gcs_world.axes);
    bz = ProjectZ(ex, ey, ez, &g_gcs_world.axes);
    reach = 6.0f;
    span_x = fabsf(bx - ax);
    span_z = fabsf(bz - az);
    left = (int)((((ax + bx) - span_x) * 0.5f - reach - -96.0f) * 0.083333336f);
    top = (int)((((az + bz) - span_z) * 0.5f - reach - -48.0f) * 0.083333336f);
    right = (int)((((ax + bx) + span_x) * 0.5f + reach - -96.0f) * 0.083333336f);
    bottom = (int)((((az + bz) + span_z) * 0.5f + reach - -48.0f) * 0.083333336f);
    left = Max(left, 0);
    top = Max(top, 0);
    right = Min(right, 15);
    bottom = Min(bottom, 7);
    columns = right - left + 1;
    rows = bottom - top + 1;
    if ((rows < 1) | (columns < 1)) {
        rows = 0;
        columns = 0;
    }
    half = length * 0.5f;
    skip = 16 - columns;
    out = g_gcs_world.found;
    row_end = &g_gcs_world.cells[top * 16 + left] + columns - 16;
    last = row_end + rows * 16;
    next = row_end;
    cell = &g_gcs_world.global;
    cx = px + half * dx;
    cy = py + half * dy;
    cz = pz + half * dz;
    for (;;) {
        item = cell->items;
        end = item + cell->count;
        for (; item != end; item++) {
            if ((item->flags & mask) == value) {
                float x;
                float y;
                float z;
                float along;
                float nearest;
                float limit;

                x = item->center.x - cx;
                y = item->center.y - cy;
                z = item->center.z - cz;
                limit = item->radius;
                along = x * dx + y * dy + z * dz;
                nearest = Clamp(along, half);
                if (nearest * nearest - (along + along) * nearest + (x * x + y * y + z * z) < limit * limit)
                    *out++ = item;
            }
        }
        if (next == row_end) {
            if (next == last)
                break;
            row_end = next + 16;
            cell = next + skip;
            next = cell + 1;
        } else {
            cell = next;
            next++;
        }
    }
    return out - g_gcs_world.found;
}
