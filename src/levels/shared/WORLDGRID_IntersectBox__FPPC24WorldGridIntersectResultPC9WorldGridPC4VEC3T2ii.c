/* WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii
 * -- 1028 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the items of a two-dimensional grid whose boxes overlap a world-
 * space box. An item is written to the output when its flags match under the
 * mask and its packed 10/10/12-bit bounds overlap. It returns the number of
 * items written.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/shared/LEVEL_01_095AA0.c.
 */

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Item {
    unsigned short flags_00;
} Item;

typedef struct Box {
    unsigned int low_00;
    unsigned int high_04;
} Box;

typedef struct Node {
    struct Node *next_00;
    Box box_04;
    Item item_0C;
} Node;

typedef struct Entry {
    Box box_00;
    unsigned short flags_08;
    Item *item_0C;
} Entry;

typedef struct Cell {
    Node *nodes_00;
    unsigned short first_04;
    unsigned short count_06;
} Cell;

typedef struct Grid {
    int width_00;
    int height_04;
    Vec3 origin_08;
    char pad_14[0x44 - 0x14];
    Vec3 scale_44;
    char pad_50[0x60 - 0x50];
    Cell *cells_60;
    Entry *entries_64;
} Grid;

extern float floorf(float x);
extern float ceilf(float x);

static __inline__ int *Max(int *a, int *b)
{
    return *b < *a ? a : b;
}

static __inline__ int MaxInt(int a, int b)
{
    return b < a ? a : b;
}

static __inline__ int MinInt(int a, int b)
{
    return a < b ? a : b;
}

static __inline__ int IsOutside(Box *box, int flags, int mask, int value, int left, int right, unsigned int bottom, unsigned int top, int back, int front)
{
    return ((flags & mask) ^ value)
        | (right < (int)(box->low_00 & 0x3FF)) | (top < box->low_00) | (front < (int)(box->low_00 & 0xFFC00))
        | ((int)(box->high_04 & 0x3FF) < left) | (box->high_04 < bottom) | ((int)(box->high_04 & 0xFFC00) < back);
}

int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(Item **out, Grid *grid, Vec3 *low, Vec3 *high, int mask, int value)
{
    int y0;
    int y1;
    int x0, z0, x1, z1;
    int width, height;
    int first_x, first_z, last_x, last_z;
    int pitch;
    int left, right, back, front, left_end, back_end;
    int offset;
    int columns, rows;
    int cell_back, cell_front;
    int zero;
    unsigned int bottom, top;
    Cell *row;
    Entry *entries;
    Item **next;

    y0 = (int)floorf(grid->scale_44.y * (low->y - grid->origin_08.y));
    if (y0 >= 0x1000)
        return 0;
    y1 = (int)ceilf(grid->scale_44.y * (high->y - grid->origin_08.y));
    if (y1 < 0)
        return 0;
    x0 = (int)floorf(grid->scale_44.x * (low->x - grid->origin_08.x)) + 0x100;
    z0 = (int)floorf(grid->scale_44.z * (low->z - grid->origin_08.z)) + 0x100;
    x1 = (int)ceilf(grid->scale_44.x * (high->x - grid->origin_08.x)) + 0x100;
    z1 = (int)ceilf(grid->scale_44.z * (high->z - grid->origin_08.z)) + 0x100;
    width = grid->width_00;
    height = grid->height_04;
    first_x = (x0 >> 9) - 1;
    first_z = (z0 >> 9) - 1;
    last_x = x1 >> 9;
    last_z = z1 >> 9;
    if ((last_z < 0) | ((width - 1 < first_x) | (last_x < 0) | (height - 1 < first_z)))
        return 0;
    last_x = MinInt(last_x, width - 1);
    pitch = width * sizeof(Cell);
    first_x = MaxInt(first_x, 0);
    zero = 0;
    columns = last_x - first_x + 1;
    last_z = MinInt(last_z, height - 1);
    first_z = MaxInt(first_z, 0);
    offset = (first_z * width + first_x) * sizeof(Cell);
    rows = last_z - first_z + 1;
    front = (z1 << 10) - (first_z << 19);
    left = x0 - (first_x << 9);
    left_end = left - (columns << 9);
    right = x1 - (first_x << 9);
    back = (z0 << 10) - (first_z << 19);
    back_end = back - (rows << 19);
    bottom = *Max(&y0, &zero) << 20;
    if (y1 >= 0xFFF)
        top = 0xFFFFFFFF;
    else
        top = ((y1 + 1) << 20) - 1;
    entries = grid->entries_64;
    next = out;
    row = (Cell *)((char *)grid->cells_60 + offset);
    cell_back = back;
    cell_front = front;
    while (back_end < cell_back) {
        Cell *cell = row;
        Cell *next_row = (Cell *)((char *)row + pitch);
        int cell_left = left;
        int cell_right = right;

        while (left_end < cell_left) {
            int next_left = cell_left - 0x200;
            int next_right = cell_right - 0x200;
            Cell *next_cell = cell + 1;
            Entry *entry = entries + cell->first_04;
            Entry *end = entry + cell->count_06;
            Node *node;

            for (; entry != end; entry++) {
                int outside = IsOutside(&entry->box_00, entry->flags_08, mask, value, cell_left, cell_right, bottom, top, cell_back, cell_front);

                *next = entry->item_0C;
                if (!outside)
                    next++;
            }
            for (node = cell->nodes_00; node != 0; node = node->next_00) {
                int outside = IsOutside(&node->box_04, node->item_0C.flags_00, mask, value, cell_left, cell_right, bottom, top, cell_back, cell_front);

                *next = &node->item_0C;
                if (!outside)
                    next++;
            }
            cell_left = next_left;
            cell_right = next_right;
            cell = next_cell;
        }
        cell_front -= 0x80000;
        cell_back -= 0x80000;
        row = next_row;
    }
    return next - out;
}
