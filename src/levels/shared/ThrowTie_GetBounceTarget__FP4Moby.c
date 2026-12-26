/* ThrowTie_GetBounceTarget__FP4Moby -- 720 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the enemy the thrown bow tie bounces to: looks through what is close to it, skips
 * the one just hit and what cannot be hit or is behind a wall, and prefers targets the
 * player can see and that were not hit before.
 * The squared distance of a target is also checked against the start value of the hit distance:
 * when it is larger, the distance over the ground takes its place. Nothing reads the outcome and
 * the compiler removes this check, so it is a reconstruction. What it leaves in the retail code is
 * an order: the start value of the hit distance is stored before the squared distance is loaded
 * for the square root. Without the check the compiler loads first and stores later.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct PLAYER PLAYER;

typedef struct Moby Moby;

typedef struct ThrowTieContent {
    PLAYER *player;                         /* 0x000 */
    char pad_004[0x158];
    Moby *hitTargets[5];                    /* 0x15C */
    Moby *lastTarget;                       /* 0x170 */
} ThrowTieContent;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x1C];
    ThrowTieContent *content;               /* 0x58 */
    char pad_5C[8];
    int flags;                              /* 0x64 */
};

typedef struct MobyCollResult {
    Moby *moby;                             /* 0x00 */
    float distanceSquared;                  /* 0x04 */
} MobyCollResult;

typedef struct CollSurfaceInfo {
    char pad_00[0x20];
} CollSurfaceInfo;

extern float sqrtf(float x);
extern int MOBYCOLL_FindMobysInSphereSorted__FP14MobyCollResultiPC4VEC3fiii25MobyFormCollisionCategory(
    MobyCollResult *results, int max, const VEC3 *center, float radius, int include, int exclude, int categories,
    int category);
extern int ThrowTie_IsTargetVisible__FP6PLAYERP4Moby(PLAYER *player, Moby *target);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int towardsCamera,
    int useDefaultHeight);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDist, CollSurfaceInfo *info,
    const VEC3 *start, const VEC3 *end, float dist, int a, int b, int flags, unsigned int mask);

static __inline__ int WasHit(const ThrowTieContent *content, const Moby *moby)
{
    int found = 0;
    unsigned int i;

    for (i = 0; i < 5; i++) {
        if (content->hitTargets[i] == moby) {
            found = 1;
            break;
        }
    }
    return found;
}

static __inline__ float GroundDistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return x * x + z * z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

Moby *ThrowTie_GetBounceTarget__FP4Moby(Moby *self)
{
    MobyCollResult results[10];
    CollSurfaceInfo info;
    VEC3 dir;
    VEC3 targetPos;
    VEC3 start;
    float hitDist;
    ThrowTieContent *content = self->content;
    Moby *best = 0;
    unsigned int bestPriority = 0;
    unsigned int count;
    unsigned int i;

    count = MOBYCOLL_FindMobysInSphereSorted__FP14MobyCollResultiPC4VEC3fiii25MobyFormCollisionCategory(results, 10,
        &self->pos, 8.0f, 0xC69, 0x801, 2, 0);
    for (i = 0; i < count; i++) {
        Moby *target = results[i].moby;
        unsigned int priority = 0;
        int wasHit;
        float range;
        float distance;

        if (ThrowTie_IsTargetVisible__FP6PLAYERP4Moby(content->player, target)) {
            priority = 2;
        }
        if (target == content->lastTarget) {
            continue;
        }
        if (target->flags & 0x408) {
            continue;
        }
        wasHit = WasHit(content, target);
        hitDist = 1000.0f;
        /* Nothing reads the range after this check. */
        range = results[i].distanceSquared;
        if (range > hitDist) {
            range = GroundDistanceSquared(&target->pos, &self->pos);
        }
        distance = sqrtf(results[i].distanceSquared);
        MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(target, &targetPos, 0, 1);
        Subtract(&dir, &targetPos, &self->pos);
        Scale(&dir, 1.0f / distance);
        AddScaled(&start, &self->pos, &dir, 0.1f);
        if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&hitDist, &info, &start, &dir, distance,
                0x828, 0, 0, 0)) {
            continue;
        }
        if (!wasHit) {
            priority++;
        }
        if (priority == 3) {
            best = target;
            break;
        }
        if (priority > bestPriority) {
            best = target;
            bestPriority = priority;
        }
    }
    return best;
}
