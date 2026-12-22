/* func_L01_069ED0 -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sizes a cell grid around a box: grows the box by half a cell on each side, then
 * works out the inverse cell size and the number of cells, at least one, along
 * x and z.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC2 {
    float x;
    float z;
} VEC2;

typedef struct GridSize {
    int columns;
    int rows;
} GridSize;

extern float ceilf(float x);

void func_L01_069ED0(float cellHeight, VEC3 *gridMin, VEC3 *gridMax, VEC2 *inverseCell,
                     GridSize *size, const VEC3 *boxMin, const VEC3 *boxMax, const VEC2 *cell)
{
    float halfHeight = cellHeight * 0.5f;
    float width;
    float depth;

    gridMin->x = boxMin->x - cell->x * 0.5f;
    gridMin->y = boxMin->y - halfHeight;
    gridMin->z = boxMin->z - cell->z * 0.5f;
    gridMax->x = boxMax->x + cell->x * 0.5f;
    gridMax->y = boxMax->y + halfHeight;
    gridMax->z = boxMax->z + cell->z * 0.5f;
    inverseCell->x = 1.0f / cell->x;
    inverseCell->z = 1.0f / cell->z;

    width = gridMax->x - gridMin->x;
    depth = gridMax->z - gridMin->z;
    size->columns = (int)ceilf(width * inverseCell->x);
    if (size->columns <= 0)
        size->columns = 1;
    size->rows = (int)ceilf(depth * inverseCell->z);
    if (size->rows <= 0)
        size->rows = 1;
}
