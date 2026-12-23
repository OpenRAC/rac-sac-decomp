/* ZIPLINE_TestEnterState__FP7RATCHET -- 464 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a box that extends two units around the object, collects the
 * registered objects in both pools and takes the first one of kind 5 whose
 * class is ZipLineController. Otherwise the result is null.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_050BF8.c.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 min;
    float pad0C;
    Vec3 max;
    float pad1C;
    float spare[4]; /* unused; the retail frame reserves these 16 bytes */
} Box;

typedef struct {
    char pad00[0x30];
    int name;
} ClassInfo;

typedef struct {
    char pad00[0x10];
    Vec3 normal;
} Surface;

typedef struct {
    char pad00[0x20];
    Vec3 forward;
    float pad2C;
    Vec3 pos;
    float pad3C;
    ClassInfo *cls;
    char pad44[0x54 - 0x44];
    Surface *surface;
} Object;

typedef struct {
    char pad00[2];
    unsigned char kind;
    char pad03;
    Object *object;
} Entry;

typedef struct {
    char pad00[0x68];
} Pool;

typedef struct {
    char pad00[0x20];
    Object *target;
} Tracker;

extern Vec3 D_L03_002D38C0;
extern char D_L03_002D38D0[];
extern Pool G_dynaGrid[2];
extern Entry **g_dynaGridResults;
extern Tracker g_Zipline;

extern int SIG_CalcCaseInsensitiveSignature__FPCc(char *name);
extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(Entry **out, Pool *pool, Vec3 *min, Vec3 *max, int a, int b);

static __inline__ Entry **Gather(Vec3 *min, Vec3 *max, int a, int b)
{
    Entry **out = g_dynaGridResults;
    Pool *pool = G_dynaGrid;

    do {
        out += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(out, pool, min, max, a, b);
        pool++;
    } while (pool < G_dynaGrid + 2);
    return out;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void SetBox(Box *box, Vec3 *center, Vec3 *extent)
{
    box->min.x = center->x - extent->x;
    box->min.y = center->y - extent->y;
    box->min.z = center->z - extent->z;
    box->max.x = center->x + extent->x;
    box->max.y = center->y + extent->y;
    box->max.z = center->z + extent->z;
}

Object *ZIPLINE_TestEnterState__FP7RATCHET(Object *o)
{
    Vec3 extent;
    Box box;
    Entry **last;
    Entry **list;
    Entry **p;
    Entry **end;
    Object *found;
    int name;
    int count;
    Vec3 *min;

    extent = D_L03_002D38C0;
    name = SIG_CalcCaseInsensitiveSignature__FPCc(D_L03_002D38D0);
    SetBox(&box, &o->pos, &extent);
    min = &box.min;
    last = Gather(min, &box.max, 0x1FFF, 0x1430);
    list = g_dynaGridResults;
    count = last - list;
    p = list;
    end = p + count;
    for (; p != end; p++) {
        if ((*p)->kind != 5)
            continue;
        found = (*p)->object;
        if (found->cls->name != name)
            continue;
        if (Dot(&found->surface->normal, &o->forward) > 0.0f) {
            g_Zipline.target = found;
            return found;
        }
        break;
    }
    return 0;
}
