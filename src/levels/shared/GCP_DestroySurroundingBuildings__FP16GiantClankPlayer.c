/* GCP_DestroySurroundingBuildings__FP16GiantClankPlayer -- 652 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the breakable buildings around a point in front of the giant Clank
 * player and hits each of them.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

struct Moby;

typedef struct MobyCollPrims {
    unsigned char count; /* 0x00 */
    void *prims;         /* 0x04 */
} MobyCollPrims;

typedef struct MobyForm {
    char pad_00[0x10];
    MobyCollPrims *prims; /* 0x10 */
    void *mesh;           /* 0x14 */
    char pad_18[0x34 - 0x18];
} MobyForm;

typedef struct MobyType {
    int field_00;
    MobyForm *forms; /* 0x04 */
    char pad_08[0x20 - 0x08];
    int (*hit)(struct Moby *moby, int kind, float damage, int arg3, int arg4, int arg5,
        struct Moby *source); /* 0x20 */
    char pad_24[0x30 - 0x24];
    unsigned int id; /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    float field_3C;
    MobyType *type;     /* 0x40 */
    unsigned char form; /* 0x44 */
} Moby;

typedef struct WorldGridIntersectResult {
    int field_00;
    Moby *moby; /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct GiantClankPlayer {
    char pad_000[0xAC];
    VEC3 offset; /* 0xAC */
    char pad_0B8[0x260 - 0xB8];
    Moby *moby; /* 0x260 */
    char pad_264[0xAC0 - 0x264];
    VEC3 direction; /* 0xAC0 */
} GiantClankPlayer;

extern const WorldGridIntersectResult **g_dynaGridResults;
extern WorldGrid G_dynaGrid[2];
extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
    const WorldGridIntersectResult **out, const WorldGrid *grid, const VEC3 *min, const VEC3 *max,
    int mask, int flags);
extern void *BREAKABLE_GetFromGridLink__FPC24WorldGridIntersectResult(
    const WorldGridIntersectResult *result);
extern int COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(const VEC3 *pos,
    float radius, const void *mesh, const Moby *matrix);
extern int MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
    const VEC3 *pos, float radius, const void *prims, int count, const Moby *matrix);

static __inline__ void SetBox(VEC3 *min, VEC3 *max, const VEC3 *center, float radius)
{
    min->x = center->x - radius;
    min->y = center->y - radius;
    min->z = center->z - radius;
    max->x = center->x + radius;
    max->y = center->y + radius;
    max->z = center->z + radius;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Add(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ const WorldGridIntersectResult **CollectLinks(const VEC3 *min, const VEC3 *max, int mask,
    int flags)
{
    const WorldGridIntersectResult **out = g_dynaGridResults;
    const WorldGrid *grid = G_dynaGrid;

    do {
        out += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(out,
            grid, min, max, mask, flags);
        grid++;
    } while (grid < G_dynaGrid + 2);
    return out;
}

static __inline__ const WorldGridIntersectResult **CollectLinksInSphere(const VEC3 *center, float radius,
    int mask, int flags)
{
    VEC3 min;
    VEC3 max;

    SetBox(&min, &max, center, radius);
    return CollectLinks(&min, &max, mask, flags);
}

void GCP_DestroySurroundingBuildings__FP16GiantClankPlayer(GiantClankPlayer *self)
{
    VEC3 center;
    Moby *targets[32];
    const WorldGridIntersectResult **out;
    const WorldGridIntersectResult **link;
    const WorldGridIntersectResult **end;
    int resultCount;
    int count = 0;
    int i;

    AddScaled(&center, &self->moby->pos, &self->direction, 3.2f);
    Add(&center, &self->offset);

    out = CollectLinksInSphere(&center, 3.2f, -0x1391, 0x401);

    resultCount = out - g_dynaGridResults;
    link = g_dynaGridResults;
    end = link + resultCount;
    for (; link != end; link++) {
        Moby *moby = (*link)->moby;

        if (BREAKABLE_GetFromGridLink__FPC24WorldGridIntersectResult(*link) != 0
            || moby->type->id == 0x7FDCCD6) {
            const MobyForm *form = &moby->type->forms[moby->form];

            if (form->mesh != 0
                    ? COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(&center, 3.2f,
                          form->mesh, moby)
                    : form->prims != 0
                          && (unsigned char)MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
                              &center, 3.2f, form->prims->prims, form->prims->count, moby)) {
                targets[count] = moby;
                count++;
                if (count >= 32) {
                    break;
                }
            }
        }
    }

    for (i = 0; i < count; i++) {
        targets[i]->type->hit(targets[i], 2, 1.0f, 1, 0, 0, self->moby);
    }
}
