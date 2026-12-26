/* CollisionController_HandleObstacles__FP19ColCtrlr_UpdateDataUi -- 1036 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes each of the controlled objects out of the things that are in its way: first out of one object with
 * collision primitives that its sphere touches, then out of the first solid object with a collision mesh that
 * the grids have near it. The object moves away from the point of contact, or along the normal when its center
 * lies on the surface.
 *
 * The search of the grids is a member of a small object without data. The retail frame has 16 bytes for it that
 * no instruction uses; without the object the values behind it have other places in the frame.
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
    const MobyCollPrim *prims;      /* 0x04 */
} MobyCollPrimList;

/* One of the forms of a moby: the primitives for normal collisions, those for bullets, and the mesh. */
typedef struct MobyForm {
    char pad_00[0xC];
    const MobyCollPrimList *prims[2]; /* 0x0C */
    const CollisionMesh *mesh;      /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
} Moby;

typedef struct CollisionEntry {
    Moby *moby;                     /* 0x00 */
} CollisionEntry;

typedef struct ColCtrlr_UpdateData {
    CollisionEntry *entry;          /* 0x00 */
    char pad_04[0x10];
    float radius;                   /* 0x14 */
    char pad_18[8];
} ColCtrlr_UpdateData;

/* An object that a search of the grids has found. */
typedef struct WorldGridIntersectResult {
    char pad_00[4];
    Moby *owner;                    /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct PackedSurfaceInfo {
    unsigned short type;            /* 0x00 */
    unsigned short flags;           /* 0x02 */
} PackedSurfaceInfo;

extern "C" {
extern WorldGrid G_dynaGrid[2];
extern const WorldGridIntersectResult **g_dynaGridResults;
extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
    const WorldGridIntersectResult **results, const WorldGrid *grid, const VEC3 *min, const VEC3 *max, int include,
    int exclude);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **mobys, int max,
    const VEC3 *center, float radius, int include, int exclude, int categories, int category);
extern int MOBYCOLL_IntersectSphereWithPrims__FPfP4VEC3T1PC4VEC3fPC12MobyCollPrimiPC7MATRIX4(float *outRadius,
    VEC3 *outPoint, VEC3 *outNormal, const VEC3 *center, float radius, const MobyCollPrim *prims, int count,
    const MATRIX4 *matrix);
extern unsigned char COL_IntersectSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC7MATRIX4i(
    float *outRadius, VEC3 *outPoint, VEC3 *outNormal, PackedSurfaceInfo *outSurface, const VEC3 *center, float radius,
    const CollisionMesh *mesh, const MATRIX4 *matrix, int flags);
}

/* The box around a sphere. */
static inline void SphereBounds(VEC3 *min, VEC3 *max, const VEC3 *center, float radius)
{
    min->x = center->x - radius;
    min->y = center->y - radius;
    min->z = center->z - radius;
    max->x = center->x + radius;
    max->y = center->y + radius;
    max->z = center->z + radius;
}

/* A search of the two grids. The results go to one shared list, so the object itself holds no data; the functions
   that search the grids keep room for it in their stack frame. */
class DynaGridQuery {
public:
    ~DynaGridQuery() {}

    int IntersectBox(const VEC3 *min, const VEC3 *max, int include, int exclude)
    {
        const WorldGridIntersectResult **out = g_dynaGridResults;

        for (unsigned int i = 0; i < 2; i++) {
            out += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
                out, &G_dynaGrid[i], min, max, include, exclude);
        }
        return out - g_dynaGridResults;
    }

    int IntersectSphere(const VEC3 *center, float radius, int include, int exclude)
    {
        VEC3 low;
        VEC3 high;

        SphereBounds(&low, &high, center, radius);
        return IntersectBox(&low, &high, include, exclude);
    }
};

static inline void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static inline void Scale(VEC3 *out, float s, const VEC3 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

/* The way out of something that a sphere touches. */
static inline void GetPush(VEC3 *push, const VEC3 *pos, const VEC3 *hit, const VEC3 *normal, float distance,
                           float radius)
{
    if (distance < 0.001f) {
        Scale(push, radius, normal);
    } else {
        Subtract(push, hit, pos);
        Scale(push, push, 1.0f - radius / distance);
    }
}

/* Whether a moby is of a kind that is in the way. */
static inline unsigned char IsObstacle(const Moby *moby)
{
    unsigned int bit = 1 << moby->type->category;

    return (0x8034 & bit) != 0;
}

static inline unsigned char IntersectPrims(float *distance, VEC3 *hit, VEC3 *normal, const VEC3 *pos, float radius,
                                           const MobyCollPrimList *prims, const Moby *moby)
{
    return MOBYCOLL_IntersectSphereWithPrims__FPfP4VEC3T1PC4VEC3fPC12MobyCollPrimiPC7MATRIX4(distance, hit, normal,
        pos, radius, prims->prims, prims->count, (const MATRIX4 *)moby);
}

extern "C" void CollisionController_HandleObstacles__FP19ColCtrlr_UpdateDataUi(ColCtrlr_UpdateData *data,
    unsigned int count)
{
    for (unsigned int i = 0; i < count; i++) {
        Moby *moby = data[i].entry->moby;
        float radius = data[i].radius;
        VEC3 pos;
        Moby *other;

        Copy(&pos, &moby->pos);
        if (MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(&other, 1, &pos,
                radius, 0xA9, 0x81, 0x8034, 0)) {
            const MobyCollPrimList *prims = other->type->forms[other->form].prims[0];
            VEC3 normal;
            VEC3 hit;
            float distance;

            if (prims != 0 && IntersectPrims(&distance, &hit, &normal, &pos, radius, prims, other)) {
                VEC3 push;

                GetPush(&push, &pos, &hit, &normal, distance, radius);
                Add(&pos, &pos, &push);
                Copy(&moby->pos, &pos);
            }
        }
        {
            DynaGridQuery query;
            int found = query.IntersectSphere(&pos, radius, 0x229, 0x201);
            const WorldGridIntersectResult **it = g_dynaGridResults;
            const WorldGridIntersectResult **end = it + found;

            for (; it != end; it++) {
                const Moby *obstacle = (*it)->owner;
                const CollisionMesh *mesh;

                if (!IsObstacle(obstacle))
                    continue;
                mesh = obstacle->type->forms[obstacle->form].mesh;
                if (mesh != 0) {
                    VEC3 normal;
                    VEC3 hit;
                    PackedSurfaceInfo surface;
                    float distance;

                    if (COL_IntersectSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC7MATRIX4i(
                            &distance, &hit, &normal, &surface, &pos, radius, mesh, (const MATRIX4 *)obstacle, 0)) {
                        VEC3 push;

                        GetPush(&push, &pos, &hit, &normal, distance, radius);
                        Add(&pos, &pos, &push);
                        Copy(&moby->pos, &pos);
                    }
                    break;
                }
            }
        }
    }
}
