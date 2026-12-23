/* COL_CheckSphereMeshClsn__FRC6Sphere -- 1092 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the cells of the active collision mesh that the sphere overlaps and tells
 * whether the sphere touches any of their triangles.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    VEC3 pos;     /* 0x00 */
    float radius; /* 0x0C */
} Sphere;

typedef struct {
    char pad_0[0x4C];
} ColFileTriangle;

typedef struct {
    char pad_0[0xC];
    ColFileTriangle *tris;  /* 0x0C */
    unsigned short *counts; /* 0x10 */
    unsigned short **lists; /* 0x14 */
    char pad_18[8];
    int nx;                 /* 0x20 */
    int ny;                 /* 0x24 */
    int nz;                 /* 0x28 */
    VEC3 cell;              /* 0x2C */
    VEC3 min;               /* 0x38 */
    VEC3 max;               /* 0x44 */
} CollisionMesh;

extern CollisionMesh *D_L01_0027DEAC;

extern int COL_CheckTriSphereClsn__FRC15ColFileTriangleRC6SphereP4VEC3(const ColFileTriangle *tri, const Sphere *sphere, VEC3 *out);

static __inline__ int *Min(int *a, int *b)
{
    return *a < *b ? a : b;
}

static __inline__ int *Clamp(int *v, int *lo, int *hi)
{
    return *v < *lo ? lo : (*hi < *v ? hi : v);
}

static __inline__ int LastCell(float *pos, float *size, int *count)
{
    int cell = (int)(*pos / *size);
    int last = *count - 1;

    return *Min(&cell, &last);
}

static __inline__ int FirstCell(float *pos, float *size, int *count)
{
    int cell = (int)(*pos / *size);
    int first = 0;
    int last = *count - 1;

    return *Clamp(&cell, &first, &last);
}

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

int COL_CheckSphereMeshClsn__FRC6Sphere(const Sphere *sphere)
{
    VEC3 min;
    VEC3 max;
    int x0, x1;
    int y0, y1;
    int z0, z1;
    int x, y, z;

    Set(&min, -sphere->radius + sphere->pos.x, -sphere->radius + sphere->pos.y, -sphere->radius + sphere->pos.z);
    Set(&max, sphere->radius + sphere->pos.x, sphere->radius + sphere->pos.y, sphere->radius + sphere->pos.z);

    if (max.x < D_L01_0027DEAC->min.x || max.y < D_L01_0027DEAC->min.y || max.z < D_L01_0027DEAC->min.z ||
        min.x > D_L01_0027DEAC->max.x || min.y > D_L01_0027DEAC->max.y || min.z > D_L01_0027DEAC->max.z) {
        return 0;
    }

    Sub(&max, &max, &D_L01_0027DEAC->min);
    Sub(&min, &min, &D_L01_0027DEAC->min);
    x1 = LastCell(&max.x, &D_L01_0027DEAC->cell.x, &D_L01_0027DEAC->nx);
    x0 = FirstCell(&min.x, &D_L01_0027DEAC->cell.x, &D_L01_0027DEAC->nx);
    y1 = LastCell(&max.y, &D_L01_0027DEAC->cell.y, &D_L01_0027DEAC->ny);
    y0 = FirstCell(&min.y, &D_L01_0027DEAC->cell.y, &D_L01_0027DEAC->ny);
    z1 = LastCell(&max.z, &D_L01_0027DEAC->cell.z, &D_L01_0027DEAC->nz);
    z0 = FirstCell(&min.z, &D_L01_0027DEAC->cell.z, &D_L01_0027DEAC->nz);

    for (z = z0; z <= z1; z++) {
        for (y = y0; y <= y1; y++) {
            for (x = x0; x <= x1; x++) {
                int index = D_L01_0027DEAC->nx * D_L01_0027DEAC->ny * z + D_L01_0027DEAC->nx * y + x;
                int count = D_L01_0027DEAC->counts[index];
                unsigned short *list = D_L01_0027DEAC->lists[index];
                int i;

                for (i = 0; i < count; i++) {
                    if (COL_CheckTriSphereClsn__FRC15ColFileTriangleRC6SphereP4VEC3(&D_L01_0027DEAC->tris[list[i]], sphere, 0)) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
