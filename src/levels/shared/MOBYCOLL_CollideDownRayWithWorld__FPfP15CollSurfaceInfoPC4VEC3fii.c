/* MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii
 * -- 612 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests the segment from a point down to the given depth against the level
 * triangle grid, then against the grid or the shape list of every object
 * collected near that segment. The surface record receives the normal,
 * colour, object and node kind of the nearest hit. Returns 1 on a hit, with
 * the depth written through the second argument, and 0 otherwise.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_020570.c.
 */

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Shapes {
    unsigned char count;
    char pad01[3];
    void *items;
} Shapes;

typedef struct Part {
    char pad00[0xC];
    Shapes *shapes;
    int pad10;
    void *grid;
    char pad18[0x34 - 0x18];
} Part;

typedef struct Model {
    char pad00[4];
    Part *parts;
    void *grid;
} Model;

typedef struct Obj {
    char pad00[0x40];
    Model *model;
    unsigned char part;
} Obj;

typedef struct Node {
    char pad00[2];
    unsigned char kind;
    char pad03;
    Obj *obj;
} Node;

typedef struct Surface {
    float normal[3];
    short color[2];
    Obj *obj;
    int kind;
} Surface;

typedef struct Query {
    int pad00;
    float depth;
    void *grid;
    Shapes *shapes;
} Query;

extern char G_dynaGrid[];
extern Node **g_dynaGridResults;
extern void *G_pPrimaryCollisionMesh;

extern int COL_CollideDownRayWithWorldMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3PC13CollisionMesh(float *depth, Surface *surface, short *color, Vec3 *pos, void *grid);
extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(Node **list, char *region, Vec4 *lo, Vec3 *hi, int a, int b);
extern int COL_CollideDownRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3PC13CollisionMeshPC7MATRIX4(float *depth, Surface *surface, short *color, Vec3 *pos, void *grid, Obj *obj);
extern int MOBYCOLL_CollideDownRayWithPrims__FPfP4VEC3PC4VEC3PC12MobyCollPrimiPC7MATRIX4(float *depth, Surface *surface, Vec3 *pos, void *items, int count, Obj *obj);

static __inline__ void Below(Vec4 *d, Vec3 *s, float depth)
{
    d->x = s->x;
    d->y = s->y - depth;
    d->z = s->z;
}

static __inline__ Obj *GetShape(Node *n, void **grid, Shapes **shapes)
{
    Obj *o;
    Obj *t;
    Part *part;

    switch (n->kind) {
    case 2:
        t = n->obj;
        part = &t->model->parts[t->part];
        *grid = part->grid;
        *shapes = part->shapes;
        o = t;
        break;
    case 3:
        o = n->obj;
        *grid = o->model->grid;
        *shapes = 0;
        break;
    case 4:
        o = n->obj;
        *grid = o->model->grid;
        *shapes = 0;
        break;
    default:
        *grid = 0;
        *shapes = 0;
        break;
    }
    return o;
}

int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float depth, float *out, Surface *surface, Vec3 *pos, int a, int b)
{
    Vec4 low;
    Query query;
    Vec4 *lo;
    char *region;
    Node **cursor;
    Node **p;
    Node **end;
    Node *n;
    Obj *o;
    void **grid;
    Shapes **shapes;
    int hit;
    int count;

    query.depth = depth;
    hit = 0;
    if (COL_CollideDownRayWithWorldMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3PC13CollisionMesh(&query.depth, surface, surface->color, pos, G_pPrimaryCollisionMesh) != 0) {
        hit = 1;
        surface->kind = hit;
    }
    Below(&low, pos, query.depth);
    lo = &low;
    cursor = g_dynaGridResults;
    region = G_dynaGrid;
    do {
        cursor += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(cursor, region, lo, pos, a, b);
        region += 0x68;
    } while (region < G_dynaGrid + 0xD0);
    count = cursor - g_dynaGridResults;
    p = g_dynaGridResults;
    end = p + count;
    for (; p != end; p++) {
        grid = &query.grid;
        shapes = &query.shapes;
        n = *p;
        o = GetShape(n, grid, shapes);
        if (query.grid != 0) {
            if (COL_CollideDownRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3PC13CollisionMeshPC7MATRIX4(&query.depth, surface, surface->color, pos, query.grid, o) != 0) {
                hit = 1;
                surface->kind = n->kind;
                surface->obj = n->obj;
            }
        } else if (query.shapes != 0) {
            if (MOBYCOLL_CollideDownRayWithPrims__FPfP4VEC3PC4VEC3PC12MobyCollPrimiPC7MATRIX4(&query.depth, surface, pos, query.shapes->items, query.shapes->count, o) != 0) {
                hit = 1;
                surface->kind = n->kind;
                surface->obj = n->obj;
                surface->color[0] = 0;
                surface->color[1] = 0;
            }
        }
    }
    if (hit) {
        *out = query.depth;
    }
    return hit;
}
