/* MOBYCOLL_CompressSnowmanByWorld__FPC4VEC3T0fffiii -- 824 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shortens a sphere cone (two spheres of different radius and the space between them) that sweeps from a
 * point along a direction until it touches neither the level nor the objects of the grids. Returns the
 * length that is left.
 *
 * The search of the two grids is a member of a small object without data that has an empty inline
 * destructor, as in the other searches of this kind. The retail frame holds four bytes for it that no
 * instruction uses.
 *
 * GetShape is adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_020570.c.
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

extern "C" {
extern const WorldGridIntersectResult **g_dynaGridResults;
extern WorldGrid G_dynaGrid[2];

extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
    const WorldGridIntersectResult **out, const WorldGrid *grid, const VEC3 *min, const VEC3 *max, int include, int exclude);

extern const CollisionMesh *COL_GetActiveMesh__Fv(void);

extern float MOBYCOLL_CompressSnowmanByWorldMesh__FPC4VEC3T0fffT0T0PC13CollisionMeshi(
    const VEC3 *start, const VEC3 *dir, float length, float radius, float slope, const VEC3 *min, const VEC3 *max, const CollisionMesh *mesh, int flags);

extern void func_L01_02BDA8(VEC3 *min, VEC3 *max, const VEC3 *start, const VEC3 *end, const VEC3 *dir, float radius, float endRadius);
extern float func_L01_02BE88(const VEC3 *start, const VEC3 *dir, float length, float radius, float slope, const CollisionMesh *mesh, const MATRIX4 *matrix, int flags);
extern float func_L01_02C1A0(const VEC3 *start, const VEC3 *dir, float length, float radius, float slope, const MobyCollPrim *prims, int count, const MATRIX4 *matrix);
}

/* A search in both grids of the moving objects. */
class DynaGridQuery {
public:
    ~DynaGridQuery() {}

    int IntersectBox(const VEC3 *min, const VEC3 *max, int include, int exclude)
    {
        const WorldGridIntersectResult **out = g_dynaGridResults;
        const WorldGrid *grid = G_dynaGrid;

        do {
            out += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
                out, grid, min, max, include, exclude);
            grid++;
        } while (grid < G_dynaGrid + 2);
        return out - g_dynaGridResults;
    }
};

/* The point at a distance along a direction. */
static __inline__ void PointAlong(VEC3 *out, const VEC3 *start, const VEC3 *dir, float distance)
{
    out->x = start->x + dir->x * distance;
    out->y = start->y + dir->y * distance;
    out->z = start->z + dir->z * distance;
}

/* What the sweep is tested against for one grid result: a mesh or a list of primitives, and its matrix.
   The two kinds of scenery are tested apart, as in the retail code, although both take the same fields. A
   result of an unknown kind has no shape; its matrix is never set, and nothing uses it then. */
static __inline__ void GetShape(const WorldGridIntersectResult *entry, const CollisionMesh **mesh, const MobyCollPrimList **prims, const MATRIX4 **matrix)
{
    switch (entry->kind) {
        case 2: {
            Moby *moby = (Moby *)entry->owner;
            const MobyForm *form = &moby->type->forms[moby->form];

            *matrix = &moby->matrix;
            *mesh = form->mesh;
            *prims = form->prims;
            break;
        }
        case 3: {
            LargeStatic *large = (LargeStatic *)entry->owner;

            *matrix = &large->matrix;
            *mesh = large->type->mesh;
            *prims = 0;
            break;
        }
        case 4: {
            SmallStatic *small = (SmallStatic *)entry->owner;

            *matrix = &small->matrix;
            *mesh = small->type->mesh;
            *prims = 0;
            break;
        }
        default:
            *mesh = 0;
            *prims = 0;
            break;
    }
}

extern "C" float MOBYCOLL_CompressSnowmanByWorld__FPC4VEC3T0fffiii(const VEC3 *start, const VEC3 *dir, float length, float radius, float endRadius, int include, int exclude, int flags)
{
    VEC3 tip;
    VEC3 lower;
    VEC3 upper;
    DynaGridQuery query;
    const CollisionMesh *foundMesh;
    const MobyCollPrimList *foundPrims;
    const WorldGridIntersectResult **it;
    const WorldGridIntersectResult **end;
    int count;

    PointAlong(&tip, start, dir, length);
    func_L01_02BDA8(&lower, &upper, start, &tip, dir, radius, endRadius);
    float widening = endRadius - radius;
    float slope = widening / length;
    length = MOBYCOLL_CompressSnowmanByWorldMesh__FPC4VEC3T0fffT0T0PC13CollisionMeshi(start, dir, length, radius, slope,
        &lower, &upper, COL_GetActiveMesh__Fv(), flags);
    if (length < 0.0009765625f)
        return length;
    PointAlong(&tip, start, dir, length);
    func_L01_02BDA8(&lower, &upper, start, &tip, dir, radius, radius + slope * length);
    count = query.IntersectBox(&lower, &upper, include, exclude);
    it = g_dynaGridResults;
    end = it + count;
    for (; it != end; it++) {
        const WorldGridIntersectResult *entry = *it;
        const MATRIX4 *matrix;

        GetShape(entry, &foundMesh, &foundPrims, &matrix);

        if (foundMesh != 0) {
            length = func_L01_02BE88(start, dir, length, radius, slope, foundMesh, matrix, flags);
        } else if (foundPrims != 0) {
            length = func_L01_02C1A0(start, dir, length, radius, slope, foundPrims->prims, foundPrims->count, matrix);
        } else {
            continue;
        }
        if (length < 0.0009765625f)
            return length;
    }
    return length;
}
