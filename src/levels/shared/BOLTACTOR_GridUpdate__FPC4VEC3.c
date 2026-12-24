/* BOLTACTOR_GridUpdate__FPC4VEC3 -- 908 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the grid cells within 35 units of a position and, when that range has
 * changed, emits the bolts stored in the newly covered cells and frees them.
 * The result of the range comparison is narrowed to a byte before it is tested,
 * as in the original code.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1517E0.c.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    unsigned char x;
    unsigned char z;
    unsigned short y;
    unsigned short active : 1;
    unsigned short kind : 3;
    unsigned short next : 12;
} Cell;

typedef struct {
    int x0, z0, x1, z1;
} Box;

typedef struct {
    char pad_0000[0x2AC];
    Cell cells[1024];       /* 0x02AC */
    int freeCell;           /* 0x1AAC */
    int width;              /* 0x1AB0 */
    int height;             /* 0x1AB4 */
    int count;              /* 0x1AB8 */
    VEC3 origin;            /* 0x1ABC */
    VEC3 size;              /* 0x1AC8 */
    VEC3 invScale;          /* 0x1AD4 */
    VEC3 scale;             /* 0x1AE0 */
    Box box;                /* 0x1AEC */
} Grid;

typedef struct {
    char pad00[0x40];
    unsigned int first;
    unsigned int second;
} BoltConfig;

extern Grid g_boltActor;
extern BoltConfig D_L01_0026B288;

extern void BOLTACTOR_GridRangeFromSphere__FP19BOLTACTOR_GridRangePC4VEC3f(Box *out, VEC3 *position, float radius);
extern unsigned short *BOLTACTOR_GridGetCell__Fii(int x, int z);
extern void *MOBYCOLL_FindMobyWithDownRay__FPC4VEC3fiii25MobyFormCollisionCategory(VEC3 *position, float height, int first, int second, int mask, int hook);
extern void BOLTACTOR_EmitResting__F16BOLTACTOR_FormIDPC4VEC3PC4Moby(int kind, VEC3 *position, void *support);
extern void BOLTACTOR_EmitFalling__F16BOLTACTOR_FormIDPC4VEC3(int kind, VEC3 *position);

static inline void CopyBox(Box *d, const Box *s)
{
    *d = *s;
}

static inline int IsTrue(unsigned char value)
{
    return value;
}

static inline int SameBox(const Box *a, const Box *b)
{
    return IsTrue(a->x0 == b->x0 && a->z0 == b->z0 && a->x1 == b->x1 && a->z1 == b->z1);
}

static inline void GetCellPosition(VEC3 *out, Cell *cell, int cellX, int cellZ)
{
    float x = g_boltActor.origin.x + (float)cellX * 16.0f;
    float y = g_boltActor.origin.y;
    float z = g_boltActor.origin.z + (float)cellZ * 16.0f;

    out->x = x + (float)cell->x * g_boltActor.scale.x;
    out->y = y + (float)cell->y * g_boltActor.scale.y;
    out->z = z + (float)cell->z * g_boltActor.scale.z;
}

static inline void SpawnSupported(int kind, VEC3 *position)
{
    void *support = MOBYCOLL_FindMobyWithDownRay__FPC4VEC3fiii25MobyFormCollisionCategory(position, 0.4f, D_L01_0026B288.first | 1, D_L01_0026B288.second | 1, 0xFFFF, 0);

    if (support != 0)
        BOLTACTOR_EmitResting__F16BOLTACTOR_FormIDPC4VEC3PC4Moby(kind, position, support);
    else
        BOLTACTOR_EmitFalling__F16BOLTACTOR_FormIDPC4VEC3(kind, position);
}

static inline void SpawnCell(Cell *cell, int x, int z)
{
    VEC3 position;
    int kind;

    GetCellPosition(&position, cell, x, z);
    kind = cell->kind;
    if (cell->active)
        SpawnSupported(kind, &position);
    else
        BOLTACTOR_EmitResting__F16BOLTACTOR_FormIDPC4VEC3PC4Moby(kind, &position, 0);
}

static inline void SpawnCells(int x, int z)
{
    unsigned short *first = BOLTACTOR_GridGetCell__Fii(x, z);
    int index = *first;
    int end = 0xFFF;
    Cell *cell;

    if (index == end)
        return;
    for (;;) {
        cell = &g_boltActor.cells[index];
        SpawnCell(cell, x, z);
        index = cell->next;
        if (index == end) {
            cell->next = g_boltActor.freeCell;
            break;
        }
    }
    g_boltActor.freeCell = *first;
    *first = 0xFFF;
}

int BOLTACTOR_GridUpdate__FPC4VEC3(VEC3 *center)
{
    Box box;
    int x;
    int z;
    int x0;
    int z0;
    int x1;
    int z1;
    int minX;
    int minZ;
    int maxX;
    int maxZ;
    int inRow;

    BOLTACTOR_GridRangeFromSphere__FP19BOLTACTOR_GridRangePC4VEC3f(&box, center, 35.0f);
    if (SameBox(&box, &g_boltActor.box))
        return 0;
    z0 = box.z0;
    x0 = box.x0;
    x1 = box.x1;
    z1 = box.z1;
    minX = g_boltActor.box.x0;
    minZ = g_boltActor.box.z0;
    maxX = g_boltActor.box.x1;
    maxZ = g_boltActor.box.z1;
    for (z = z0; z <= z1; z++) {
        inRow = z >= minZ && z <= maxZ;
        for (x = x0; x <= x1; x++) {
            if (inRow && x >= minX && x <= maxX)
                continue;
            SpawnCells(x, z);
        }
    }
    CopyBox(&g_boltActor.box, &box);
    return 1;
}
