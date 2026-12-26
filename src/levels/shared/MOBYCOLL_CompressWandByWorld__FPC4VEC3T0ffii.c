/* MOBYCOLL_CompressWandByWorld__FPC4VEC3T0ffii -- 704 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shortens a capsule that sweeps from a point along a direction until it touches neither the level nor the
 * objects of the grids. Returns the length that is left. For an entry of an unknown kind the matrix
 * stays unset, as in the retail code, and nothing uses it then.
 *
 * The record of the search and the choice of the shape are adapted from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_020570.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];                  /* 0x00 */
} MATRIX4;

typedef struct CollisionMesh CollisionMesh;
typedef struct MobyCollPrim MobyCollPrim;

typedef struct MobyCollPrimList {
    unsigned char count;            /* 0x00 */
    char pad_01[3];
    MobyCollPrim *prims;            /* 0x04 */
} MobyCollPrimList;

typedef struct MobyForm {
    char pad_00[0xC];
    MobyCollPrimList *prims;        /* 0x0C */
    MobyCollPrimList *bulletPrims;  /* 0x10 */
    CollisionMesh *mesh;            /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x28];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x36];
    unsigned char layer;            /* 0x7B */
} Moby;

typedef struct StaticType {
    char pad_00[8];
    CollisionMesh *mesh;            /* 0x08 */
} StaticType;

/* The two kinds of fixed scenery the grids hold. */
typedef struct LargeStatic {
    MATRIX4 matrix;                 /* 0x00 */
    StaticType *type;               /* 0x40 */
    char pad_44[0x1C];
    unsigned char layer;            /* 0x60 */
} LargeStatic;

typedef struct SmallStatic {
    MATRIX4 matrix;                 /* 0x00 */
    StaticType *type;               /* 0x40 */
    char pad_44[0xE];
    unsigned char layer;            /* 0x52 */
} SmallStatic;

typedef struct WorldGridIntersectResult {
    char pad_00[2];
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    void *owner;                    /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct Corner {
    VEC3 v;
    float pad;
} Corner;

/* The shape of the object that is tested. */
typedef struct ShapeQuery {
    int unused_00;                  /* unused; the retail frame reserves these 4 bytes */
    const CollisionMesh *mesh;      /* 0x04 */
    const MobyCollPrimList *prims;  /* 0x08 */
} ShapeQuery;

extern const WorldGridIntersectResult **g_dynaGridResults;
extern WorldGrid G_dynaGrid[2];

extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
    const WorldGridIntersectResult **out, const WorldGrid *grid, const VEC3 *min, const VEC3 *max, int include, int exclude);

extern const CollisionMesh *COL_GetActiveMesh__Fv(void);

extern float MOBYCOLL_CompressWandByWorldMesh__FPC4VEC3T0ffT0T0PC13CollisionMesh(
    const VEC3 *start, const VEC3 *dir, float length, float radius, const VEC3 *min, const VEC3 *max, const CollisionMesh *mesh);

extern void func_L01_02AE90(VEC3 *min, VEC3 *max, const VEC3 *start, const VEC3 *end, const VEC3 *dir, float radius);
extern float func_L01_02AF60(const VEC3 *start, const VEC3 *dir, float length, float radius, const CollisionMesh *mesh, const MATRIX4 *matrix);
extern float func_L01_02B228(const VEC3 *start, const VEC3 *dir, float length, float radius, const MobyCollPrim *prims, int count, const MATRIX4 *matrix);

/* Collects what both grids hold in a box; returns the end of the results. */
static __inline__ const WorldGridIntersectResult **GatherBox(const VEC3 *min, const VEC3 *max,
                                                             int include, int exclude)
{
    const WorldGridIntersectResult **out = g_dynaGridResults;
    WorldGrid *grid = G_dynaGrid;

    do {
        out += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
            out, grid, min, max, include, exclude);
        grid++;
    } while (grid < G_dynaGrid + 2);
    return out;
}

/* The point at a distance along a direction. */
static __inline__ void PointAlong(VEC3 *out, const VEC3 *start, const VEC3 *dir, float distance)
{
    out->x = start->x + dir->x * distance;
    out->y = start->y + dir->y * distance;
    out->z = start->z + dir->z * distance;
}

float MOBYCOLL_CompressWandByWorld__FPC4VEC3T0ffii(const VEC3 *start, const VEC3 *dir, float length, float radius, int include, int exclude)
{
    Corner tip;
    Corner corners[2];
    ShapeQuery query;
    const WorldGridIntersectResult **it;
    const WorldGridIntersectResult **end;
    int count;

    PointAlong(&tip.v, start, dir, length);
    func_L01_02AE90(&corners[0].v, &corners[1].v, start, &tip.v, dir, radius);
    length = MOBYCOLL_CompressWandByWorldMesh__FPC4VEC3T0ffT0T0PC13CollisionMesh(start, dir, length, radius,
        &corners[0].v, &corners[1].v, COL_GetActiveMesh__Fv());
    PointAlong(&tip.v, start, dir, length);
    func_L01_02AE90(&corners[0].v, &corners[1].v, start, &tip.v, dir, radius);
    count = GatherBox(&corners[0].v, &corners[1].v, include, exclude) - g_dynaGridResults;
    it = g_dynaGridResults;
    end = it + count;
    for (; it != end; it++) {
        const WorldGridIntersectResult *entry = *it;
        const CollisionMesh **mesh = &query.mesh;
        const MobyCollPrimList **prims = &query.prims;
        const MATRIX4 *matrix;

        switch (entry->kind) {
        case 2: {
            Moby *moby = entry->owner;
            MobyForm *form = &moby->type->forms[moby->form];

            matrix = &moby->matrix;
            *mesh = form->mesh;
            *prims = form->prims;
            break;
        }
        case 3: {
            LargeStatic *large = entry->owner;

            matrix = &large->matrix;
            *mesh = large->type->mesh;
            *prims = 0;
            break;
        }
        case 4: {
            SmallStatic *small = entry->owner;

            matrix = &small->matrix;
            *mesh = small->type->mesh;
            *prims = 0;
            break;
        }
        default:
            *mesh = 0;
            *prims = 0;
            break;
        }

        if (query.mesh != 0)
            length = func_L01_02AF60(start, dir, length, radius, query.mesh, matrix);
        else if (query.prims != 0)
            length = func_L01_02B228(start, dir, length, radius, query.prims->prims, query.prims->count, matrix);
    }
    return length;
}
