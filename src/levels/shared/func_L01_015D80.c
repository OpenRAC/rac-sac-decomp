/* func_L01_015D80 -- 1232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests an upright capsule against the triangles of the collision mesh around
 * it: each triangle whose box, in the capsule's own frame, touches the capsule
 * is handed to the contact routine. In debug mode the triangles are drawn.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX3 {
    float m[3][4];
} MATRIX3;

typedef struct CapsuleQuery {
    MATRIX3 frame;                  /* 0x00 */
    char pad_30[0x10];
    float radius;                   /* 0x40 */
    char pad_44[8];
    float height;                   /* 0x4C */
    char pad_50[0xC];
    VEC3 mins;                      /* 0x5C */
    VEC3 maxs;                      /* 0x68 */
} CapsuleQuery;

typedef struct CapsuleBody {
    char pad_00[0x18];
    VEC3 position;                  /* 0x18 */
} CapsuleBody;

typedef struct ColFileTriangle {
    unsigned short vertex[3];       /* 0x00 */
    char pad_06[0x42];
    unsigned short flags;           /* 0x48 */
    char pad_4A[2];
} ColFileTriangle;

typedef struct CollisionMesh {
    char pad_00[8];
    VEC3 *vertices;                 /* 0x08 */
    ColFileTriangle *triangles;     /* 0x0C */
    unsigned short *counts;         /* 0x10 */
    unsigned short **lists;         /* 0x14 */
} CollisionMesh;

/* A triangle, relative to the body and in the capsule's own frame. */
typedef struct TriangleCorners {
    VEC3 offset[3];                 /* 0x00 */
    VEC3 local[3];                  /* 0x24 */
} TriangleCorners;

typedef struct EngineConfig {
    char pad_00;
    unsigned char debugDraw;        /* 0x01 */
} EngineConfig;

extern EngineConfig g_EC;

extern float fabsf(float x);
extern int COL_GetMeshGridRange__FPiN70PC13CollisionMeshPC4VEC3T9(int *a, int *b, int *c, int *d, int *e, int *f, int *g, int *h, const CollisionMesh *mesh, const VEC3 *mins, const VEC3 *maxs);
extern void VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(VEC3 *out, const MATRIX3 *m, const VEC3 *in, int hint);
extern void DEBUGDRAW_DrawTriangle__FPC4VEC3N20UiPC7MATRIX4(const VEC3 *a, const VEC3 *b, const VEC3 *c, unsigned int color, const void *matrix);
extern void func_L01_043D98(CapsuleQuery *query, CapsuleBody *body, const TriangleCorners *corners);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* The smaller of two values, without a branch. */
static __inline__ float Min(float a, float b)
{
    float distance = fabsf(b - a);

    return (a + b - distance) * 0.5f;
}

/* The larger of two values, without a branch. */
static __inline__ float Max(float a, float b)
{
    float distance = fabsf(b - a);

    return (a + b + distance) * 0.5f;
}

/* Hands a triangle to the contact routine, and draws it in debug mode. */
static __inline__ void CollideTriangle(CapsuleQuery *query, CapsuleBody *body, const TriangleCorners *corners,
                                       const ColFileTriangle *triangle, const VEC3 *vertices)
{
    if (g_EC.debugDraw)
        DEBUGDRAW_DrawTriangle__FPC4VEC3N20UiPC7MATRIX4(&vertices[triangle->vertex[0]], &vertices[triangle->vertex[1]], &vertices[triangle->vertex[2]], 0xFFFF0000, 0);
    func_L01_043D98(query, body, corners);
}

/* Tells whether the box around three points misses the capsule's box. */
static __inline__ int IsOutside(const CapsuleQuery *query, const VEC3 *p)
{
    float x0 = p[0].x;
    float y0 = p[0].y;
    float z0 = p[0].z;
    float x1 = p[1].x;
    float y1 = p[1].y;
    float z1 = p[1].z;
    float x2 = p[2].x;
    float y2 = p[2].y;
    float z2 = p[2].z;
    float minX = Min(x0, Min(x1, x2));
    float minY = Min(y0, Min(y1, y2));
    float minZ = Min(z0, Min(z1, z2));
    float maxX = Max(x0, Max(x1, x2));
    float maxY = Max(y0, Max(y1, y2));
    float maxZ = Max(z0, Max(z1, z2));
    float radius = query->radius;
    float height = query->height;
    float lowest = -radius;

    return minX > radius || maxX < lowest
        || minY > radius || maxY < lowest
        || minZ > height + radius || maxZ < lowest;
}

void func_L01_015D80(CapsuleQuery *query, CapsuleBody *body, const CollisionMesh *mesh)
{
    TriangleCorners corners;
    int x0;
    int x1;
    int xStep;
    int y0;
    int y1;
    int yStep;
    int z0;
    int z1;
    const ColFileTriangle *triangles;
    const VEC3 *vertices;
    int x;
    int y;
    int z;
    int i;
    int count;
    unsigned char outside;
    const unsigned short *list;
    const unsigned short *counts;
    unsigned short **lists;
    const ColFileTriangle *triangle;

    if (COL_GetMeshGridRange__FPiN70PC13CollisionMeshPC4VEC3T9(&x0, &x1, &xStep, &y0, &y1, &yStep, &z0, &z1, mesh, &query->mins, &query->maxs)) {
        vertices = mesh->vertices;
        triangles = mesh->triangles;
        for (x = x0; x != x1; x += xStep) {
            for (y = y0; y != y1; y += yStep) {
                counts = mesh->counts + (x + y);
                lists = mesh->lists + (x + y);
                for (z = z0; z != z1; z++) {
                    count = counts[z];
                    list = lists[z];
                    for (i = 0; i < count; i++) {
                        triangle = &triangles[list[i]];
                        if (!(triangle->flags & 0x10)) {
                            Sub(&corners.offset[0], &vertices[triangle->vertex[0]], &body->position);
                            Sub(&corners.offset[1], &vertices[triangle->vertex[1]], &body->position);
                            Sub(&corners.offset[2], &vertices[triangle->vertex[2]], &body->position);
                            VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(&corners.local[0], &query->frame, &corners.offset[0], 0);
                            VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(&corners.local[1], &query->frame, &corners.offset[1], 0);
                            VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(&corners.local[2], &query->frame, &corners.offset[2], 0);
                            outside = IsOutside(query, corners.local);
                            if (outside) {
                                if (g_EC.debugDraw)
                                    DEBUGDRAW_DrawTriangle__FPC4VEC3N20UiPC7MATRIX4(&vertices[triangle->vertex[0]], &vertices[triangle->vertex[1]], &vertices[triangle->vertex[2]], 0xFF0000FF, 0);
                            } else {
                                CollideTriangle(query, body, &corners, triangle, vertices);
                            }
                        }
                    }
                }
            }
        }
    }
}
