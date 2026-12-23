/* MOBYCOLL_CollideParabolaWithGrid__FPfP4VEC3P15CollSurfaceInfoPC4VEC3N23ffT3N23fii
 * -- 640 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a sphere along an accelerated path and finds its first contact with a
 * registered object. It gathers the proxies that overlap the given bounds
 * from two pools and tests each one, with its mesh or, when it has none, with
 * its shape list. Every contact shortens the time limit. When something was
 * hit it writes the time, the kind and the object and returns 1, otherwise 0.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_021B10.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Mesh Mesh;
typedef struct Shape Shape;

typedef struct {
    unsigned char count;
    char pad_01[3];
    Shape *shapes;
} Part;

typedef struct {
    char pad_00[0xC];
    Part *part;
    int w_10;
    Mesh *mesh;
    char pad_18[0x34 - 0x18];
} Entry;

typedef struct {
    int w_00;
    Entry *entries;
    Mesh *mesh;
} Model;

typedef struct {
    char pad_00[0x40];
    Model *model;
    unsigned char idx;
} Obj;

typedef struct {
    unsigned short id;
    unsigned char kind;
    unsigned char pool;
    Obj *owner;
} Proxy;

typedef struct {
    short part;
    short flags;
} Surface;

typedef struct {
    Vec3 normal;
    Surface surface;
    Obj *object;
    int kind;
} Hit;

typedef struct {
    char pad_00[0x68];
} Pool;

/* the geometry found for one proxy and the time of its contact */
typedef struct {
    int unused_00; /* unused; the retail frame reserves these 4 bytes */
    Mesh *mesh;
    Part *part;
    float time;
} Query;

extern Proxy **g_dynaGridResults;
extern Pool G_dynaGrid[2];

extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(Proxy **list, Pool *pool, Vec3 *lo, Vec3 *hi, int a, int b);
extern int COL_CollideParabolaWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3N24ffT4fPC13CollisionMeshPC7MATRIX4(float *time, Vec3 *point, Vec3 *normal, Surface *surface, const Vec3 *start, const Vec3 *velocity,
                       const Vec3 *accel, const Vec3 *clip, Mesh *mesh, Obj *object, float radius, float duration, float offset);
extern int MOBYCOLL_CollideParabolaWithPrims__FPfP4VEC3T1PC4VEC3N23ffPC12MobyCollPrimiPC7MATRIX4(float *time, Vec3 *point, Vec3 *normal, const Vec3 *start, const Vec3 *velocity, const Vec3 *accel,
                       const Shape *shapes, int count, const Obj *object, float radius, float duration);

static inline int Collect(Vec3 *lo, Vec3 *hi, int a, int b)
{
    Proxy **list = g_dynaGridResults;
    unsigned int i;

    for (i = 0; i < 2; i++)
        list += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(list, &G_dynaGrid[i], lo, hi, a, b);
    return list - g_dynaGridResults;
}

static inline void GetMesh(Proxy *proxy, Obj **owner, Mesh **mesh, Part **part)
{
    Entry *entry;
    Obj *o;

    switch (proxy->kind) {
    case 2:
        o = proxy->owner;
        entry = &o->model->entries[o->idx];
        *mesh = entry->mesh;
        *part = entry->part;
        *owner = o;
        break;
    case 3:
        *owner = proxy->owner;
        *mesh = (*owner)->model->mesh;
        *part = 0;
        break;
    case 4:
        *owner = proxy->owner;
        *mesh = (*owner)->model->mesh;
        *part = 0;
        break;
    default:
        *mesh = 0;
        *part = 0;
        break;
    }
}

int MOBYCOLL_CollideParabolaWithGrid__FPfP4VEC3P15CollSurfaceInfoPC4VEC3N23ffT3N23fii(float *time, Vec3 *point, Hit *hit, const Vec3 *start, const Vec3 *velocity, const Vec3 *accel, Vec3 *lo,
                Vec3 *hi, const Vec3 *clip, int a, int b, float radius, float duration, float offset)
{
    Proxy **it;
    Proxy **end;
    Proxy *found;
    int count;

    found = 0;
    count = Collect(lo, hi, a, b);
    it = g_dynaGridResults;
    end = it + count;
    for (; it != end; it++) {
        Proxy *proxy = *it;
        Obj *o;
        Query query;
        Mesh **mesh;
        Part **part;

        mesh = &query.mesh;
        part = &query.part;
        GetMesh(proxy, &o, mesh, part);
        if (query.mesh != 0) {
            if (COL_CollideParabolaWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3N24ffT4fPC13CollisionMeshPC7MATRIX4(&query.time, point, &hit->normal, &hit->surface, start, velocity, accel, clip, query.mesh, o, radius, duration, offset)) {
                found = proxy;
                duration = query.time;
            }
        } else if (query.part != 0) {
            float t;

            if (MOBYCOLL_CollideParabolaWithPrims__FPfP4VEC3T1PC4VEC3N23ffPC12MobyCollPrimiPC7MATRIX4(&t, point, &hit->normal, start, velocity, accel, query.part->shapes, query.part->count, o, radius, duration)) {
                found = proxy;
                duration = t;
                hit->surface.part = 0;
                hit->surface.flags = 0;
            }
        }
    }
    if (found != 0) {
        *time = duration;
        hit->kind = found->kind;
        hit->object = found->owner;
        return 1;
    }
    return 0;
}
