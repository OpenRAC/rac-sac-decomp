/* func_L01_016A08 -- 688 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a tapered limb, from a movable base to a round tip, against the level and the objects that the grids hold
 * in its box. With a contact it moves the tip by the offset of the most urgent one, stores the base and the delta
 * of that contact, and returns 1. Without a contact it stores the base that was pushed the farthest, or the base
 * as it was, and returns 0.
 * The matrix of an entry of an unknown kind is never set; nothing uses it, since such an entry has no shape.
 *
 * GetShape is adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_020570.c. That project has this
 * function too, in src/levels/01_pokitaru/LEVEL_01_00D308.cc.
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
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
} Moby;

typedef struct StaticType {
    char pad_00[8];
    CollisionMesh *mesh;            /* 0x08 */
} StaticType;

/* The two kinds of fixed scenery the grids hold. */
typedef struct LargeStatic {
    MATRIX4 matrix;                 /* 0x00 */
    StaticType *type;               /* 0x40 */
} LargeStatic;

typedef struct SmallStatic {
    MATRIX4 matrix;                 /* 0x00 */
    StaticType *type;               /* 0x40 */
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

typedef struct LimbShape {
    char pad_00[0xC];
    VEC3 base;                      /* 0x0C */
    VEC3 tip;                       /* 0x18 */
    char pad_24[8];
    VEC3 hitDelta;                  /* 0x2C: from the axis of the limb to the contact */
    float u;                        /* 0x38: the place of the base along its two axes */
    float v;                        /* 0x3C */
} LimbShape;

/* The working record of the test. The tests of the meshes and of the primitives keep the most urgent contact in it. */
typedef struct LimbQuery {
    char pad_00[0x5C];
    VEC3 low;                       /* 0x5C */
    VEC3 high;                      /* 0x68 */
    VEC3 hitOffset;                 /* 0x74 */
    VEC3 hitBase;                   /* 0x80 */
    char pad_8C[4];
    float hitU;                     /* 0x90 */
    float hitV;                     /* 0x94 */
    VEC3 farBase;                   /* 0x98 */
    float farDist2;                 /* 0xA4 */
    float farU;                     /* 0xA8 */
    float farV;                     /* 0xAC */
    VEC3 hitDelta;                  /* 0xB0 */
    float hitRatio;                 /* 0xBC: 1.0e30f until there is a contact */
    float hitDepth;                 /* 0xC0 */
} LimbQuery;

extern "C" {
extern const WorldGridIntersectResult **g_dynaGridResults;
extern WorldGrid G_dynaGrid[2];

extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
    const WorldGridIntersectResult **out, const WorldGrid *grid, const VEC3 *min, const VEC3 *max, int include, int exclude);

extern const CollisionMesh *COL_GetActiveMesh__Fv(void);
extern void func_L01_015A30(LimbQuery *limb, LimbShape *shape);
extern void func_L01_015D80(LimbQuery *limb, LimbShape *shape, const CollisionMesh *mesh);
extern void func_L01_016250(LimbQuery *limb, LimbShape *shape, const CollisionMesh *mesh, const MATRIX4 *matrix);
extern void func_L01_016738(LimbQuery *limb, LimbShape *shape, const MobyCollPrim *prims, int count, const MATRIX4 *matrix);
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

/* Finds the collision shape of an entry, a mesh or a list of primitives, and its matrix. The two kinds of
   scenery are tested apart, as in the retail code, although both take the same fields. */
static inline const MATRIX4 *GetShape(const WorldGridIntersectResult *entry, const CollisionMesh **mesh,
                                      const MobyCollPrimList **prims)
{
    const MATRIX4 *matrix;

    switch (entry->kind) {
    case 2: {
        Moby *moby = (Moby *)entry->owner;
        MobyForm *form = &moby->type->forms[moby->form];

        matrix = &moby->matrix;
        *mesh = form->mesh;
        *prims = form->prims;
        break;
    }
    case 3: {
        LargeStatic *large = (LargeStatic *)entry->owner;

        matrix = &large->matrix;
        *mesh = large->type->mesh;
        *prims = 0;
        break;
    }
    case 4: {
        SmallStatic *small = (SmallStatic *)entry->owner;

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

static inline void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

extern "C" int func_L01_016A08(LimbShape *shape, int include, int exclude)
{
    LimbQuery limb;
    DynaGridQuery query;
    const CollisionMesh *mesh;
    const MobyCollPrimList *prims;
    const WorldGridIntersectResult **it;
    const WorldGridIntersectResult **end;
    int count;

    func_L01_015A30(&limb, shape);
    if (COL_GetActiveMesh__Fv() != 0) {
        func_L01_015D80(&limb, shape, COL_GetActiveMesh__Fv());
    }
    count = query.IntersectBox(&limb.low, &limb.high, include, exclude);
    it = g_dynaGridResults;
    end = it + count;
    for (; it != end; it++) {
        const MATRIX4 *matrix = GetShape(*it, &mesh, &prims);

        if (mesh != 0) {
            func_L01_016250(&limb, shape, mesh, matrix);
        } else if (prims != 0) {
            func_L01_016738(&limb, shape, prims->prims, prims->count, matrix);
        }
    }
    if (limb.hitRatio == 1.0e30f) {
        shape->base = limb.farBase;
        shape->v = limb.farV;
        shape->u = limb.farU;
        return 0;
    }
    Add(&shape->tip, &shape->tip, &limb.hitOffset);
    shape->base = limb.hitBase;
    shape->v = limb.hitV;
    shape->u = limb.hitU;
    shape->hitDelta = limb.hitDelta;
    return 1;
}
