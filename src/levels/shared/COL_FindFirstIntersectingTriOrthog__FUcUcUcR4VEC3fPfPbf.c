/* COL_FindFirstIntersectingTriOrthog__FUcUcUcR4VEC3fPfPbf -- 1748 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks along one axis for the nearest triangle of the active collision mesh that a point meets
 * within the given length. The point is clamped to the bounds of the mesh, the cells of the
 * grid along the axis are searched one after the other, and the index of the nearest triangle
 * is returned, or -1. The distance and the side that was hit are stored if they are asked for;
 * with a side, the search prefers hits from the front by the given radius.
 *
 * Note: the range test of the clipped length at the end of a step is read by nobody and leaves
 * no instruction. Its trace is the order of the two saved float registers: the clipped length
 * is counted often enough to come before the nearest distance.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct ColFileTriangle {
    char pad_00[0x4C];
} ColFileTriangle;

typedef struct CollisionMesh {
    char pad_00[0xC];
    ColFileTriangle *tris;                  /* 0x0C */
    unsigned short *counts;                 /* 0x10: triangles of each cell */
    unsigned short **lists;                 /* 0x14: triangle numbers of each cell */
    char pad_18[8];
    int nx;                                 /* 0x20 */
    int ny;                                 /* 0x24 */
    int nz;                                 /* 0x28 */
    VEC3 cell;                              /* 0x2C */
    VEC3 min;                               /* 0x38 */
    VEC3 max;                               /* 0x44 */
} CollisionMesh;

extern CollisionMesh *D_L01_0027DEAC;
extern float D_L01_002BA89C;                /* the largest float */

extern float floorf(float x);
extern int COL_CheckTriClsnOrthog__FUcUcUcRC15ColFileTriangleR4VEC3fPfPb(unsigned char axis, unsigned char axis1,
    unsigned char axis2, const ColFileTriangle *tri, VEC3 *pos, float length, float *distance, unsigned char *back);

static __inline__ float *Axis(VEC3 *v, int axis)
{
    return &v->x + axis;
}

static __inline__ int *Item(int *v, int axis)
{
    return v + axis;
}

static __inline__ int *Min(int *a, int *b)
{
    return *a < *b ? a : b;
}

static __inline__ float *Clamp(float *v, float *lo, float *hi)
{
    return *v < *lo ? lo : (*hi < *v ? hi : v);
}

static __inline__ void ClampVec(VEC3 *v, VEC3 *lo, VEC3 *hi)
{
    v->x = *Clamp(&v->x, &lo->x, &hi->x);
    v->y = *Clamp(&v->y, &lo->y, &hi->y);
    v->z = *Clamp(&v->z, &lo->z, &hi->z);
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ int Floor(float x)
{
    return (int)floorf(x);
}

/* The grid cell of a position along one axis. */
static __inline__ int GridCell(VEC3 *v, int axis)
{
    int cell = Floor((*Axis(v, axis) - *Axis(&D_L01_0027DEAC->min, axis)) / *Axis(&D_L01_0027DEAC->cell, axis));
    int last = *Item(&D_L01_0027DEAC->nx, axis) - 1;

    return *Min(&cell, &last);
}

/* The number of a cell. */
static __inline__ int CellIndex(int x, int y, int z)
{
    int index = D_L01_0027DEAC->nx * D_L01_0027DEAC->ny * z;

    index += D_L01_0027DEAC->nx * y;
    index += x;
    return index;
}

int COL_FindFirstIntersectingTriOrthog__FUcUcUcR4VEC3fPfPbf(unsigned char axis, unsigned char axis1, unsigned char axis2,
    VEC3 *pos, float length, float *out, unsigned char *back, float radius)
{
    VEC3 end;
    VEC3 start;
    int cell[3];
    int last[3];
    float distance;
    unsigned char side;
    float best;
    float span;                             /* the length inside the mesh */
    unsigned char bestSide;
    int hit;
    int index;
    int stop;
    int inside;

    distance = D_L01_002BA89C;
    best = D_L01_002BA89C;
    side = 0;
    bestSide = 0;
    hit = -1;
    if (radius < 0.01f) {
        radius = 0.01f;
    }
    if (*Axis(pos, axis1) < *Axis(&D_L01_0027DEAC->min, axis1)) {
        return -1;
    }
    if (*Axis(pos, axis2) < *Axis(&D_L01_0027DEAC->min, axis2)) {
        return -1;
    }
    if (*Axis(pos, axis1) > *Axis(&D_L01_0027DEAC->max, axis1)) {
        return -1;
    }
    if (*Axis(pos, axis2) > *Axis(&D_L01_0027DEAC->max, axis2)) {
        return -1;
    }
    Copy(&start, pos);
    ClampVec(&start, &D_L01_0027DEAC->min, &D_L01_0027DEAC->max);
    Copy(&end, pos);
    *Axis(&end, axis) += length;
    ClampVec(&end, &D_L01_0027DEAC->min, &D_L01_0027DEAC->max);
    span = *Axis(&end, axis) - *Axis(&start, axis);
    if (span == 0.0f) {
        return -1;
    }
    cell[0] = GridCell(&start, 0);
    cell[1] = GridCell(&start, 1);
    cell[2] = GridCell(&start, 2);
    last[axis] = GridCell(&end, axis);
    last[axis1] = cell[axis1];
    last[axis2] = cell[axis2];
    index = CellIndex(cell[0], cell[1], cell[2]);
    stop = CellIndex(last[0], last[1], last[2]);
    while (index <= stop) {
        unsigned short *tri;
        unsigned short *triEnd;

        index = CellIndex(cell[0], cell[1], cell[2]);
        if (D_L01_0027DEAC->lists != 0) {
            tri = D_L01_0027DEAC->lists[index];
            triEnd = tri + D_L01_0027DEAC->counts[index];
            for (; tri < triEnd; tri++) {
                if (COL_CheckTriClsnOrthog__FUcUcUcRC15ColFileTriangleR4VEC3fPfPb(axis, axis1, axis2, &D_L01_0027DEAC->tris[*tri],
                        &start, span, &distance, &side)) {
                    if (back != 0) {
                        if (side) {
                            distance = distance + radius;
                        } else {
                            distance = distance - radius;
                        }
                        if (distance <= 0.0f) {
                            distance -= 0.01f;
                            side = 1;
                        }
                    }
                    if (distance < best) {
                        best = distance;
                        bestSide = side;
                        hit = *tri;
                    }
                }
            }
            if (index == stop) {
                break;
            }
        }
        inside = span >= 0.0f && span <= length;
        cell[axis]++;
    }
    if (back != 0) {
        *back = bestSide;
    }
    if (out != 0) {
        *out = best;
    }
    return hit;
}
