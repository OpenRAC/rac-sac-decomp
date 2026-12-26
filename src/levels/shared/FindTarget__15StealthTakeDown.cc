/* FindTarget__15StealthTakeDown -- 940 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for the enemy the player can take down silently: in the space in front of the
 * player, of the right faction, at about the same height, turned away and close enough.
 * Returns the one that is the most straight ahead, or 0.
 *
 * Shape 4 has a branch of its own with the same body as all shapes but 5. The compiler merged the
 * two; the retail code still loads the number 4 and compares nothing with it.
 *
 * The search of the grids is a member of a small object without data. The retail frame has room for
 * it between the box and the difference of the positions that no instruction uses; without the
 * object the difference has another place in the frame.
 *
 * As in the retail code, the difference of the positions is stored and never read back.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct FactionVtbl {
    char pad_00[0x68];
    short getOffset;                        /* 0x68 */
    int (*get)(void *self);                 /* 0x6C */
} FactionVtbl;

typedef struct Faction {
    char pad_00[8];
    const FactionVtbl *vtbl;                /* 0x08 */
} Faction;

typedef struct Behavior {
    char pad_00[4];
    Faction *faction;                       /* 0x04 */
} Behavior;

typedef struct EnemyVtbl {
    char pad_00[8];
    short getBehaviorOffset;                /* 0x08 */
    Behavior *(*getBehavior)(void *self);   /* 0x0C */
} EnemyVtbl;

typedef struct Enemy {
    float health;                           /* 0x00 */
    const EnemyVtbl *vtbl;                  /* 0x04 */
} Enemy;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;                     /* 0x3C */
} MobyClass;

typedef struct CollShape {
    int kind;                               /* 0x00 */
    char pad_04[0x10];
    float radius;                           /* 0x14 */
    float unk_18;
    float depth;                            /* 0x1C */
} CollShape;

typedef struct CollData {
    int unk_00;
    const CollShape *shape;                 /* 0x04 */
} CollData;

typedef struct MobyForm {
    char pad_00[0xC];
    const CollData *coll;                   /* 0x0C */
    char pad_10[0x24];
} MobyForm;

typedef struct MobyType {
    int unk_00;
    const MobyForm *forms;                  /* 0x04 */
    char pad_08[8];
    const MobyClass *mobyClass;             /* 0x10 */
    char pad_14[0x37];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct Moby {
    VEC3 right;                             /* 0x00 */
    float pad_0C;
    VEC3 up;                                /* 0x10 */
    float pad_1C;
    VEC3 forward;                           /* 0x20 */
    float pad_2C;
    VEC3 pos;                               /* 0x30 */
    float pad_3C;
    const MobyType *type;                   /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[0x13];
    Enemy *state;                           /* 0x58 */
} Moby;

typedef struct WorldGridIntersectResult {
    int unk_00;
    Moby *moby;                             /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *player;                           /* 0x10 */
} StateMachine;

typedef struct StealthTakeDownConfig {
    char pad_00[0x38];
    int faction;                            /* 0x38 */
} StealthTakeDownConfig;

typedef struct StealthTakeDown {
    char pad_00[4];
    StateMachine *machine;                  /* 0x04 */
    char pad_08[4];
    const StealthTakeDownConfig *config;    /* 0x0C */
} StealthTakeDown;

extern "C" {
extern const VEC3 D_L01_002AA2A8;
extern WorldGrid G_dynaGrid[2];
extern const WorldGridIntersectResult **g_dynaGridResults;
extern float sqrtf(float x);

extern void GetAABBFromPyramid__FP4VEC3T0PC4VEC3N42(VEC3 *lo, VEC3 *hi, const VEC3 *center, const VEC3 *size,
    const VEC3 *x, const VEC3 *y, const VEC3 *z);

extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
    const WorldGridIntersectResult **results, const WorldGrid *grid, const VEC3 *min, const VEC3 *max,
    int include, int exclude);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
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

static inline Enemy *GetEnemy(const Moby *moby)
{
    return (moby->type->mobyClass->flags & 0x4000) ? moby->state : 0;
}

static inline Behavior *GetBehavior(Enemy *enemy)
{
    return enemy->vtbl->getBehavior((char *)enemy + enemy->vtbl->getBehaviorOffset);
}

static inline int GetFaction(const Behavior *behavior)
{
    Faction *faction = behavior->faction;

    if (faction != 0)
        return faction->vtbl->get((char *)faction + faction->vtbl->getOffset);
    return -2;
}

static inline void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* The size of the enemy's collision shape on the ground. */
static inline float GetRadius(const Moby *moby)
{
    const CollShape *shape = moby->type->forms[moby->form].coll->shape;

    if (shape->kind == 5)
        return Sqrt(shape->radius * shape->radius + shape->depth * shape->depth);
    if (shape->kind == 4)
        return shape->radius;
    return shape->radius;
}

static inline float FlatDot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->z * b->z;
}

static inline unsigned char IsNearZero(float x)
{
    float epsilon = 0.00001f;

    if (!(__builtin_fabsf(x) <= epsilon))
        return 0;
    return 1;
}

/* How straight ahead the enemy is: 1 when right in front, less to the side. */
static inline float GetDot(float dot, float distSq)
{
    if (IsNearZero(distSq))
        return 1.0f;
    return dot / sqrtf(distSq);
}

extern "C" Moby *FindTarget__15StealthTakeDown(StealthTakeDown *self)
{
    Moby *player = self->machine->player;
    VEC3 size = D_L01_002AA2A8;
    VEC3 boxMin;
    VEC3 boxMax;
    DynaGridQuery query;
    VEC3 diff;
    const WorldGridIntersectResult **result;
    const WorldGridIntersectResult **end;
    int count;
    Moby *best;
    float bestDot;

    GetAABBFromPyramid__FP4VEC3T0PC4VEC3N42(&boxMin, &boxMax, &player->pos, &size, &player->right, &player->up,
        &player->forward);
    count = query.IntersectBox(&boxMin, &boxMax, 0x469, 1);
    result = g_dynaGridResults;
    end = result + count;
    best = 0;
    bestDot = 0.906307793f;
    for (; result != end; result++) {
        Moby *moby = (*result)->moby;
        Enemy *enemy;
        Behavior *behavior;
        float dot;
        float distSq;
        float reach;

        if (moby->type->category != 1)
            continue;
        enemy = GetEnemy(moby);
        if (enemy == 0)
            continue;
        behavior = GetBehavior(enemy);
        if (behavior == 0)
            continue;
        if (GetFaction(behavior) != self->config->faction)
            continue;
        Subtract(&diff, &moby->pos, &player->pos);
        if (__builtin_fabsf(diff.y) >= 0.3f)
            continue;
        dot = FlatDot(&diff, &player->forward);
        if (dot <= 0.0f)
            continue;
        if (FlatDot(&moby->forward, &player->forward) <= 0.0f)
            continue;
        distSq = diff.x * diff.x + diff.z * diff.z;
        reach = GetRadius(moby) + 2.0f;
        if (reach * reach < distSq)
            continue;
        if (dot * dot < distSq * (bestDot * bestDot))
            continue;
        bestDot = GetDot(dot, distSq);
        best = moby;
    }
    return best;
}
