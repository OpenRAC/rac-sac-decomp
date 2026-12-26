/* MOBYCOL_IntersectSweptSphereWithWorld__FPfP4VEC3P15CollSurfaceInfoPC4VEC3T3ffiiT1iiUib -- 1064 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sweeps a sphere along a move against the level and against the objects of the grids whose
 * layer is in the mask, meshes above a number of triangles left out. Each hit shortens the
 * move; stores the time of the first contact, the contact and what was hit. Returns 1 for a hit.
 *
 * The search of the grids is a member of a small object without data. The retail frame has four
 * bytes for it that no instruction uses; without the object the values behind it have other places.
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

typedef struct CollisionMesh {
    int triangleCount;              /* 0x00 */
} CollisionMesh;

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

typedef struct PackedSurfaceInfo {
    unsigned short type;            /* 0x00 */
    unsigned short flags;           /* 0x02 */
} PackedSurfaceInfo;

typedef struct CollSurfaceInfo {
    VEC3 point;                     /* 0x00 */
    PackedSurfaceInfo surface;      /* 0x0C */
    void *owner;                    /* 0x10 */
    int kind;                       /* 0x14 */
} CollSurfaceInfo;

extern "C" {
extern const CollisionMesh *G_pPrimaryCollisionMesh;
extern const WorldGridIntersectResult **g_dynaGridResults;
extern WorldGrid G_dynaGrid[2];

extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
    const WorldGridIntersectResult **results, const WorldGrid *grid, const VEC3 *min,
    const VEC3 *max, int include, int exclude);

extern int COL_IntersectSweptSphereWithWorldMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3T4ffPC13CollisionMeshi(
    float *time, VEC3 *pos, VEC3 *point, PackedSurfaceInfo *surface, const VEC3 *start,
    const VEC3 *move, float maxTime, float radius, const CollisionMesh *mesh, int flags);

extern int COL_IntersectSweptSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3T4ffPC13CollisionMeshPC7MATRIX4T1(
    float *time, VEC3 *pos, VEC3 *point, PackedSurfaceInfo *surface, const VEC3 *start,
    const VEC3 *move, float maxTime, float radius, const CollisionMesh *mesh,
    const MATRIX4 *matrix, VEC3 *local);

extern int MOBYCOLL_IntersectSweptSphereWithPrims__FPfP4VEC3T1PC4VEC3T3ffPC12MobyCollPrimiPC7MATRIX4(
    float *time, VEC3 *pos, VEC3 *point, const VEC3 *start, const VEC3 *move, float maxTime,
    float radius, const MobyCollPrim *prims, int count, const MATRIX4 *matrix);
}

/* A search of the two grids. The results go to one shared list, so the object itself holds no data; the functions
   that search the grids keep room for it in their stack frame. */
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

/* The point that a move reaches at a time. */
static inline void PointAlong(VEC3 *out, const VEC3 *start, const VEC3 *move, float time)
{
    out->x = start->x + move->x * time;
    out->y = start->y + move->y * time;
    out->z = start->z + move->z * time;
}

/* The box around two points, widened by a radius. */
static inline void SegmentBounds(VEC3 *min, VEC3 *max, const VEC3 *a, const VEC3 *b)
{
    if (b->x > a->x) {
        min->x = a->x;
        max->x = b->x;
    } else {
        min->x = b->x;
        max->x = a->x;
    }
    if (b->y > a->y) {
        min->y = a->y;
        max->y = b->y;
    } else {
        min->y = b->y;
        max->y = a->y;
    }
    if (b->z > a->z) {
        min->z = a->z;
        max->z = b->z;
    } else {
        min->z = b->z;
        max->z = a->z;
    }
}

static inline void GrowBounds(VEC3 *min, VEC3 *max, float radius)
{
    min->x -= radius;
    min->y -= radius;
    min->z -= radius;
    max->x += radius;
    max->y += radius;
    max->z += radius;
}

/* An empty mask, or a moby without a layer, lets the object through. */
static inline unsigned char IsInLayers(const WorldGridIntersectResult *entry,
                                           unsigned int layers)
{
    unsigned int layer;
    unsigned int bit;

    if (layers == 0)
        return 1;
    switch (entry->kind) {
    case 2:
        layer = ((Moby *)entry->owner)->layer;
        if (layer == 0)
            return 1;
        break;
    case 3:
        layer = ((LargeStatic *)entry->owner)->layer;
        break;
    case 4:
        layer = ((SmallStatic *)entry->owner)->layer;
        break;
    default:
        return 0;
    }
    bit = 1 << layer;
    return (layers & bit) != 0;
}

/* Finds the collision shape of an entry, a mesh or a list of primitives, and its matrix. */
static inline const MATRIX4 *GetShape(const WorldGridIntersectResult *entry,
                                          const CollisionMesh **mesh,
                                          const MobyCollPrimList **prims)
{
    const MATRIX4 *matrix;

    switch (entry->kind) {
    case 2: {
        const Moby *moby = (const Moby *)entry->owner;
        const MobyForm *form = &moby->type->forms[moby->form];

        matrix = &moby->matrix;
        *mesh = form->mesh;
        *prims = form->prims;
        break;
    }
    case 3: {
        const LargeStatic *large = (const LargeStatic *)entry->owner;

        matrix = &large->matrix;
        *mesh = large->type->mesh;
        *prims = 0;
        break;
    }
    case 4: {
        const SmallStatic *small = (const SmallStatic *)entry->owner;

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
    return matrix;
}

extern "C" int MOBYCOL_IntersectSweptSphereWithWorld__FPfP4VEC3P15CollSurfaceInfoPC4VEC3T3ffiiT1iiUib(
    float *time, VEC3 *pos, CollSurfaceInfo *info, const VEC3 *start, const VEC3 *move,
    float maxTime, float radius, int include, int exclude, VEC3 *local, int maxTriangles,
    int flags, unsigned int layers, unsigned char testWorld)
{
    VEC3 target;
    VEC3 lower;
    VEC3 upper;
    DynaGridQuery query;
    const WorldGridIntersectResult **it;
    const WorldGridIntersectResult **end;
    int count;
    int hit = 0;

    if (testWorld) {
        if (COL_IntersectSweptSphereWithWorldMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3T4ffPC13CollisionMeshi(
                time, pos, &info->point, &info->surface, start, move, maxTime, radius,
                G_pPrimaryCollisionMesh, flags)) {
            maxTime = *time;
            info->kind = 1;
            hit = 1;
        }
    }
    PointAlong(&target, start, move, maxTime);
    SegmentBounds(&lower, &upper, start, &target);
    GrowBounds(&lower, &upper, radius);
    count = query.IntersectBox(&lower, &upper, include, exclude);
    it = g_dynaGridResults;
    end = it + count;
    for (; it != end; it++) {
        const WorldGridIntersectResult *entry = *it;

        if (IsInLayers(entry, layers)) {
            const CollisionMesh *mesh;
            const MobyCollPrimList *prims;
            const MATRIX4 *matrix = GetShape(entry, &mesh, &prims);

            if (mesh != 0) {
                if (mesh->triangleCount <= maxTriangles) {
                    if (COL_IntersectSweptSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3T4ffPC13CollisionMeshPC7MATRIX4T1(
                            time, pos, &info->point, &info->surface, start, move, maxTime, radius,
                            mesh, matrix, local)) {
                        hit = 1;
                        maxTime = *time;
                        info->kind = entry->kind;
                        info->owner = entry->owner;
                    }
                }
            } else if (prims != 0) {
                if (MOBYCOLL_IntersectSweptSphereWithPrims__FPfP4VEC3T1PC4VEC3T3ffPC12MobyCollPrimiPC7MATRIX4(
                        time, pos, &info->point, start, move, maxTime, radius, prims->prims,
                        prims->count, matrix)) {
                    hit = 1;
                    maxTime = *time;
                    info->kind = entry->kind;
                    info->owner = entry->owner;
                    info->surface.type = 0;
                    info->surface.flags = 0;
                }
            }
        }
    }
    return hit;
}
