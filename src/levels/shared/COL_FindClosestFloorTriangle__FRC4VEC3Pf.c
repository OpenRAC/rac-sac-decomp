/* COL_FindClosestFloorTriangle__FRC4VEC3Pf -- 712 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks straight down from a point through the grid of the active collision mesh, cell by
 * cell, and returns the index of the nearest triangle below, or -1. The depth is stored
 * through the second argument if it is given. The search goes down one cell at a time and
 * ends at the lowest one, or as soon as the nearest triangle lies inside the cell.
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
extern float D_L01_002BA890;                /* the largest float */
extern int COL_CheckTriRayDownClsn__FRC15ColFileTriangleRC4VEC3Pf(const ColFileTriangle *tri, const VEC3 *pos, float *depth);

static __inline__ float Get(const float *value)
{
    return *value;
}

static __inline__ int *Min(int *a, int *b)
{
    return *a < *b ? a : b;
}

/* The grid cell of a position along one axis. */
static __inline__ int GridCell(const float *pos, const float *min, const float *size, const int *count)
{
    int cell = (int)((*pos - *min) / *size);
    int last = *count - 1;

    return *Min(&cell, &last);
}

int COL_FindClosestFloorTriangle__FRC4VEC3Pf(const VEC3 *pos, float *out)
{
    int cx, cy, cz;
    int hit;
    float depth;
    float best;
    float bottom;                           /* depth of the bottom of the cell */

    if (Get(&pos->x) < Get(&D_L01_0027DEAC->min.x) || Get(&pos->x) > Get(&D_L01_0027DEAC->max.x) || Get(&pos->y) < Get(&D_L01_0027DEAC->min.y)
        || Get(&pos->z) < Get(&D_L01_0027DEAC->min.z) || Get(&pos->z) > Get(&D_L01_0027DEAC->max.z)) {
        return -1;
    }
    best = D_L01_002BA890;
    hit = -1;
    cx = GridCell(&pos->x, &D_L01_0027DEAC->min.x, &D_L01_0027DEAC->cell.x, &D_L01_0027DEAC->nx);
    cy = GridCell(&pos->y, &D_L01_0027DEAC->min.y, &D_L01_0027DEAC->cell.y, &D_L01_0027DEAC->ny);
    cz = GridCell(&pos->z, &D_L01_0027DEAC->min.z, &D_L01_0027DEAC->cell.z, &D_L01_0027DEAC->nz);
    bottom = Get(&pos->y) - (Get(&D_L01_0027DEAC->min.y) + Get(&D_L01_0027DEAC->cell.y) * cy);
    while (1) {
        int index = D_L01_0027DEAC->nx * D_L01_0027DEAC->ny * cz + D_L01_0027DEAC->nx * cy + cx;
        unsigned short *tri = D_L01_0027DEAC->lists[index];
        unsigned short *end = tri + D_L01_0027DEAC->counts[index];

        do {
            for (; tri < end; tri++) {
                if (COL_CheckTriRayDownClsn__FRC15ColFileTriangleRC4VEC3Pf(&D_L01_0027DEAC->tris[*tri], pos, &depth) && depth < best) {
                    best = depth;
                    hit = *tri;
                }
            }
            if (cy == 0 || best <= bottom) {
                goto done;
            }
            cy--;
            bottom += Get(&D_L01_0027DEAC->cell.y);
        } while (0);
    }
done:
    if (hit >= 0 && out != 0) {
        *out = best;
    }
    return hit;
}
