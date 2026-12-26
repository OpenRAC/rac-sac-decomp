/* Punch_FindBestTarget__FP6PLAYERPCQ211PunchConfig12TargetConfig -- 944 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for the target a punch should hit: something that can be punched, in front of
 * the player inside a flat cone, close enough and not too far above or below. The
 * search takes the first one that fits. The form of the player is marked as busy meanwhile.
 * C++ source. The retail frame also holds two vectors in the loop that the code never reads
 * or writes, as in PLAYER_AutoAim. As in the retail code, the size of the cone is cleared
 * before it is set, and copied twice before it is used.
 */

typedef struct VEC3 {
    union {
        struct {
            float x;
            float y;
            float z;
        };
        float m[3];
    };
} VEC3;

typedef struct CollPrim {
    int shape;                              /* 0x00 */
    char pad_04[0x10];
    VEC3 size;                              /* 0x14 */
} CollPrim;

typedef struct CollisionInfo {
    int count;                              /* 0x00 */
    const CollPrim *prims;                  /* 0x04 */
} CollisionInfo;

typedef struct MobyForm {
    char pad_00[0x10];
    const CollisionInfo *collision;         /* 0x10 */
    char pad_14[0x20];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    const MobyForm *forms;                  /* 0x04 */
    char pad_08[0x43];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[4];
    const MobyType *type;                   /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[0x1F];
    int flags;                              /* 0x64 */
} Moby;

typedef struct PlayerControl {
    char pad_00[0xC];
    unsigned short flags;                   /* 0x0C */
} PlayerControl;

typedef struct PLAYER {
    VEC3 right;                             /* 0x000 */
    float pad_00C;
    VEC3 up;                                /* 0x010 */
    float pad_01C;
    VEC3 forward;                           /* 0x020 */
    float pad_02C;
    VEC3 pos;                               /* 0x030 */
    char pad_03C[0xA58];
    PlayerControl control;                  /* 0xA94 */
} PLAYER;

typedef struct TargetConfig {
    float height;                           /* 0x00 */
    float slope;                            /* 0x04 */
    float cosine;                           /* 0x08 */
    float distance;                         /* 0x0C */
} TargetConfig;

typedef struct GridResult {
    int unk_00;
    Moby *moby;                             /* 0x04 */
} GridResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern "C" WorldGrid G_dynaGrid[];
extern "C" GridResult **g_dynaGridResults;

extern "C" void GetAABBFromPyramid__FP4VEC3T0PC4VEC3N42(VEC3 *min, VEC3 *max, const VEC3 *top, const VEC3 *size,
    const VEC3 *right, const VEC3 *up, const VEC3 *forward);
extern "C" int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(GridResult **results,
    const WorldGrid *grid, const VEC3 *min, const VEC3 *max, int flags, int unused);
extern "C" float sqrtf(float x);

static __inline__ VEC3 GetSize(const TargetConfig *config)
{
    VEC3 size = { config->slope * config->distance, config->height, config->distance };

    return size;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void SetFlag(PlayerControl *control, int flag)
{
    control->flags |= flag;
}

static __inline__ void ClearFlag(PlayerControl *control, int flag)
{
    control->flags &= ~flag;
}

/* Finds the mobys in a box. */
static __inline__ GridResult **Gather(const VEC3 *min, const VEC3 *max, int flags, int unused)
{
    GridResult **cursor = g_dynaGridResults;
    WorldGrid *grid = G_dynaGrid;

    do {
        cursor += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(cursor, grid, min,
            max, flags, unused);
        grid++;
    } while (grid < G_dynaGrid + 2);
    return cursor;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float DotXZ(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a > *b ? a : b;
}

static __inline__ float MaxSize(const VEC3 *v)
{
    return *Max(&v->x, Max(&v->y, &v->z));
}

/* The radius of the collision shape of a form. */
static __inline__ float GetRadius(const MobyType *type, int form)
{
    const CollPrim *prim = type->forms[form].collision->prims;
    float radius = 0.0f;

    switch (prim->shape) {
    case 0:
    case 4:
        radius = prim->size.x;
        break;
    case 5:
        radius = MaxSize(&prim->size);
        break;
    }
    return radius;
}

extern "C" Moby *Punch_FindBestTarget__FP6PLAYERPCQ211PunchConfig12TargetConfig(PLAYER *player, const TargetConfig *config)
{
    VEC3 min;
    VEC3 max;
    Moby *best = 0;
    float bestDistance;
    GridResult **result;
    GridResult **end;
    int numResults;

    SetFlag(&player->control, 8);
    VEC3 size = GetSize(config);

    GetAABBFromPyramid__FP4VEC3T0PC4VEC3N42(&min, &max, &player->pos, &size, &player->right,
        &player->up, &player->forward);
    numResults = Gather(&min, &max, 0x469, 1) - g_dynaGridResults;
    result = g_dynaGridResults;
    bestDistance = 1.0e30f;
    for (end = result + numResults; result != end; result++) {
        Moby *moby = (*result)->moby;
        const MobyType *type;
        VEC3 unread1;
        VEC3 delta;
        VEC3 unread2;
        float distanceSq;
        float radius;
        float reach;
        float forward;
        float distance;

        if (moby->flags & 0x408)
            continue;
        type = moby->type;
        if (((0x26 >> type->category) ^ 1) & 1)
            continue;
        Subtract(&delta, &moby->pos, &player->pos);
        if (Dot(&player->forward, &delta) < 0.0f)
            continue;
        distanceSq = delta.x * delta.x + delta.z * delta.z;
        radius = GetRadius(type, moby->form);
        reach = config->distance + radius;
        if (reach * reach < distanceSq)
            continue;
        if (distanceSq <= 0.0f)
            continue;
        if (config->height < __builtin_fabsf(delta.y))
            continue;
        forward = DotXZ(&player->forward, &delta);
        if (forward * forward < config->cosine * config->cosine * distanceSq)
            continue;
        distance = Sqrt(distanceSq) - radius;
        if (distance < bestDistance)
            best = moby;
        break;
    }
    ClearFlag(&player->control, 8);
    return best;
}
