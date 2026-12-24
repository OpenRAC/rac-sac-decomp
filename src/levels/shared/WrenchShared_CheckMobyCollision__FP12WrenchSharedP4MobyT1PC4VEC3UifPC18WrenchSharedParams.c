/* WrenchShared_CheckMobyCollision__FP12WrenchSharedP4MobyT1PC4VEC3UifPC18WrenchSharedParams -- 1308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests the spheres along the wrench against the nearby mobys, reports each
 * new hit to the wrench's hit callback, and starts the impact effect at the
 * first hit or where the averaged spheres meet the level.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1307A8.c.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    unsigned char count;        /* 0x00 */
    char pad_01[3];
    void *items;                /* 0x04 */
} MobyCollPrims;

typedef struct {
    char pad_00[0x10];
    MobyCollPrims *prims;       /* 0x10 */
    void *mesh;                 /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct {
    char pad_00[4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x18];
    void *handler;              /* 0x20 */
} MobyType;

typedef struct {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
} Moby;

typedef struct {
    int field_00;
    Moby *moby;                 /* 0x04 */
} WorldGridIntersectResult;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

typedef struct {
    Moby *struck[49];           /* 0x00 */
    char pad_C4[2];
    unsigned char count;        /* 0xC6 */
    unsigned char steps;        /* 0xC7 */
    char pad_C8;
    unsigned char started;      /* 0xC9 */
} WrenchShared;

typedef struct {
    char pad_00[8];
    int (*report)(Moby *owner, Moby *moby, VEC3 *position); /* 0x08 */
} WrenchSharedParams;

typedef struct {
    Moby *moby;                 /* 0x00 */
    float x, y, z;              /* 0x04 */
} WrenchHit;

typedef struct {
    char pad_00[0x20];
} CollSurfaceInfo;

extern WorldGridIntersectResult **g_dynaGridResults;
extern WorldGrid G_dynaGrid[2];

extern void MergeAABBWithSphere__FP4VEC3T0PC4VEC3f(VEC3 *low, VEC3 *high, const VEC3 *point, float radius);
extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
    WorldGridIntersectResult **list, const WorldGrid *grid, const VEC3 *low, const VEC3 *high, int a, int b);
extern int MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
    const VEC3 *point, float radius, void *prims, int count, Moby *moby);
extern int COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(
    const VEC3 *point, float radius, void *mesh, Moby *moby);
extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC4 *surface, VEC4 *outside, VEC4 *normal, VEC4 *push, float *depth, CollSurfaceInfo *info,
    const VEC4 *point, float radius, int a, int b, int c, unsigned int d, int e);
extern void WrenchShared_PlayHitSound__FP4Moby(Moby *owner);
extern void func_L03_161648(Moby *owner, VEC4 *position);

static __inline__ WorldGridIntersectResult **Gather(WorldGridIntersectResult **list, const VEC3 *low, const VEC3 *high, int a, int b)
{
    WorldGrid *grid = G_dynaGrid;

    do {
        list += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(list, grid, low, high, a, b);
        grid++;
    } while (grid < G_dynaGrid + 2);
    return list;
}

static __inline__ unsigned char IntersectWorld(VEC4 *surface, VEC4 *outside, const VEC4 *point, float radius, int flags)
{
    VEC4 normal;
    VEC4 push;
    CollSurfaceInfo info;
    float depth;

    return MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
        surface, outside, &normal, &push, &depth, &info, point, radius, flags, 0, 0, 0, 1);
}

static __inline__ void SetPoint(VEC4 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = 1.0f;
}

static __inline__ void AddScaled(VEC4 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ MobyForm *GetForm(const Moby *moby)
{
    return &moby->type->forms[moby->form];
}

static __inline__ int TouchesMesh(const VEC3 *point, float radius, void *mesh, Moby *moby)
{
    return COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(point, radius, mesh, moby);
}

static __inline__ unsigned char TouchesPrims(const VEC3 *point, float radius, const MobyCollPrims *prims, Moby *moby)
{
    return MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(point, radius, prims->items, prims->count, moby);
}

static __inline__ int HasHandler(const Moby *moby)
{
    return moby->type->handler != 0;
}

void WrenchShared_CheckMobyCollision__FP12WrenchSharedP4MobyT1PC4VEC3UifPC18WrenchSharedParams(
    WrenchShared *self, Moby *owner, Moby *ignore, const VEC3 *points, unsigned int count, float radius,
    const WrenchSharedParams *params)
{
    VEC4 start;
    VEC4 low;
    VEC4 high;
    WrenchHit hits[32];
    VEC4 outside;
    VEC4 center;
    WorldGridIntersectResult **list;
    WorldGridIntersectResult **first;
    WorldGridIntersectResult **end;
    WorldGridIntersectResult **p;
    WrenchHit *found;
    unsigned int n;
    unsigned int i;

    low.x = points[0].x - radius;
    low.y = points[0].y - radius;
    low.z = points[0].z - radius;
    high.x = points[0].x + radius;
    high.y = points[0].y + radius;
    high.z = points[0].z + radius;
    for (i = 1; i < count; i++) {
        if (i == 5)
            MergeAABBWithSphere__FP4VEC3T0PC4VEC3f((VEC3 *)&low, (VEC3 *)&high, &points[5], radius * 2.0f);
        else
            MergeAABBWithSphere__FP4VEC3T0PC4VEC3f((VEC3 *)&low, (VEC3 *)&high, &points[i], radius);
    }
    first = g_dynaGridResults;
    found = hits;
    list = Gather(first, (VEC3 *)&low, (VEC3 *)&high, 0x129, 0x101);
    p = g_dynaGridResults;
    end = p + (list - g_dynaGridResults);
    n = 0;
    for (; p != end; p++) {
        Moby *moby = (*p)->moby;
        MobyForm *form;
        unsigned int j;

        if (!HasHandler(moby))
            continue;
        if (moby == ignore)
            continue;
        for (j = 0; j < self->count; j++) {
            if (self->struck[j] == moby)
                goto next;
        }
        form = GetForm(moby);
        if (form->prims) {
            MobyCollPrims *prims = form->prims;
            unsigned int k;

            for (k = 0; k < count; k++) {
                if (TouchesPrims(&points[k], radius, prims, moby)) {
                    if (n < 32) {
                        hits[n].moby = moby;
                        *(VEC3 *)&hits[n].x = points[k];
                        n++;
                    }
                    break;
                }
            }
        } else {
            void *mesh = form->mesh;
            unsigned int k;

            for (k = 0; k < count; k++) {
                if (TouchesMesh(&points[k], radius, mesh, moby)) {
                    if (n < 32) {
                        hits[n].moby = moby;
                        *(VEC3 *)&hits[n].x = points[k];
                        n++;
                    }
                    break;
                }
            }
        }
    next:;
    }
    {
        WrenchHit *hit = found;
        WrenchHit *last = found + n;

        for (; hit != last; hit++) {
            WrenchShared_PlayHitSound__FP4Moby(owner);
            params->report(owner, hit->moby, (VEC3 *)&hit->x);
        }
    }
    if (n != 0)
        SetPoint(&start, (VEC3 *)&hits[0].x);
    if (!self->started) {
        if (self->count) {
            func_L03_161648(owner, &start);
            self->started = 1;
        } else if (!(self->steps & 1)) {
            float weight = 1.0f / (float)count;
            unsigned int k;

            center.x = weight * points[0].x;
            center.y = weight * points[0].y;
            center.z = weight * points[0].z;
            for (k = 1; k < count; k++) {
                AddScaled(&center, &points[k], weight);
            }
            center.w = 0.3f;
            if (IntersectWorld(&center, &outside, &center, center.w, 0x28)) {
                WrenchShared_PlayHitSound__FP4Moby(owner);
                func_L03_161648(owner, &outside);
                self->started = 1;
            }
        }
    }
    self->steps++;
}
