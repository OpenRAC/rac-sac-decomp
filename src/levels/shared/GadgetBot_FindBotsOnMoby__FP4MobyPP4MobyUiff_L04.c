/* GadgetBot_FindBotsOnMoby__FP4MobyPP4MobyUiff -- 900 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the gadget bots that stand on the given moby, by casting a ray down
 * from each nearby bot onto its collision. When the bot stack stands on it, the
 * bots of the stack are added too. Returns the number of bots found.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct PackedSurfaceInfo {
    int unk_00[4];
} PackedSurfaceInfo;

typedef struct PrimList {
    unsigned char count;        /* 0x00 */
    char pad_01[3];
    void *prims;                /* 0x04 */
} PrimList;

typedef struct MobyForm {
    char pad_00[0xC];
    PrimList *prims;            /* 0x0C */
    char pad_10[4];
    void *mesh;                 /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    int unk_00;
    MobyForm *forms;            /* 0x04 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    float pad_3C;
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[0x1F];
    unsigned char flags;        /* 0x64 */
    char pad_65[0x1B];
} Moby;

typedef struct BotList {
    char pad_00[0xC];
    Moby *bots;                 /* 0x0C */
    char pad_10[0x2C];
    unsigned int count;         /* 0x3C */
} BotList;

typedef struct BotStack {
    Moby *bots[3];              /* 0x00 */
    VEC3 pos;                   /* 0x0C */
    char pad_18[8];
    unsigned char count;        /* 0x20 */
    unsigned char active;       /* 0x21 */
} BotStack;

extern BotStack D_L04_003D26B0;

extern BotList *GadgetBot_GetType__Fv(void);
extern int COL_CollideDownRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3PC13CollisionMeshPC7MATRIX4(
    float *dist, VEC3 *hit, PackedSurfaceInfo *info, VEC3 *start, void *mesh, Moby *matrix);
extern int MOBYCOLL_CollideDownRayWithPrims__FPfP4VEC3PC4VEC3PC12MobyCollPrimiPC7MATRIX4(
    float *dist, VEC3 *hit, VEC3 *start, void *prims, int count, Moby *matrix);
extern float fabsf(float x);

static __inline__ void CopyVec3(VEC3 *d, VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ float DistSq(VEC3 *a, VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

unsigned int GadgetBot_FindBotsOnMoby__FP4MobyPP4MobyUiff(Moby *self, Moby **found, unsigned int max,
                                                          float maxDist, float maxHeight)
{
    VEC3 hit;
    PackedSurfaceInfo info;
    VEC3 start;
    PackedSurfaceInfo stackInfo;
    VEC3 stackStart;
    float dist[2];
    unsigned int n = 0;
    Moby *bot = GadgetBot_GetType__Fv()->bots;
    Moby *end = bot + GadgetBot_GetType__Fv()->count;

    while (bot != end) {
        void *mesh;
        PrimList *prims;

        if (!(bot->flags & 1)) {
            bot++;
            continue;
        }
        if (fabsf(bot->pos.y - self->pos.y) > maxHeight) {
            bot++;
            continue;
        }
        if (DistSq(&self->pos, &bot->pos) > 400.0f) {
            bot++;
            continue;
        }
        dist[0] = 1000.0f;
        CopyVec3(&start, &bot->pos);
        start.y += 0.1f;
        mesh = self->type->forms[self->form].mesh;
        prims = self->type->forms[self->form].prims;
        if (mesh != 0
            && COL_CollideDownRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3PC13CollisionMeshPC7MATRIX4(
                &dist[0], &hit, &info, &start, mesh, self)
            && dist[0] <= maxDist) {
            found[n] = bot;
            n++;
            if (n >= max)
                return n;
        }
        if (prims != 0
            && (unsigned char)MOBYCOLL_CollideDownRayWithPrims__FPfP4VEC3PC4VEC3PC12MobyCollPrimiPC7MATRIX4(
                &dist[0], &hit, &start, prims->prims, prims->count, self)) {
            found[n] = bot;
            n++;
            if (n >= max)
                return n;
        }
        bot++;
    }

    if (D_L04_003D26B0.active) {
        int onMoby = 0;
        void *mesh;
        PrimList *prims;

        dist[1] = 1000.0f;
        CopyVec3(&stackStart, &D_L04_003D26B0.pos);
        stackStart.y += 0.1f;
        mesh = self->type->forms[self->form].mesh;
        prims = self->type->forms[self->form].prims;
        if (mesh != 0
            && COL_CollideDownRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3PC13CollisionMeshPC7MATRIX4(
                &dist[1], &hit, &stackInfo, &stackStart, mesh, self)
            && dist[1] <= maxDist)
            onMoby = 1;
        if (prims != 0
            && (unsigned char)MOBYCOLL_CollideDownRayWithPrims__FPfP4VEC3PC4VEC3PC12MobyCollPrimiPC7MATRIX4(
                &dist[1], &hit, &stackStart, prims->prims, prims->count, self))
            onMoby = 1;
        if (onMoby) {
            unsigned int i;
            unsigned int j;

            for (i = 0; i < D_L04_003D26B0.count; i++) {
                Moby *stacked = D_L04_003D26B0.bots[i];
                int known = 0;

                for (j = 0; j < n; j++) {
                    if (found[j] == stacked) {
                        known = 1;
                        break;
                    }
                }
                if (!known) {
                    found[n] = stacked;
                    n++;
                    if (n >= max)
                        return n;
                }
            }
        }
    }
    return n;
}
