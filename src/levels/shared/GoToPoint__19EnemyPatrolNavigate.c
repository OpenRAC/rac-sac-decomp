/* GoToPoint__19EnemyPatrolNavigate -- 404 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the patrolling enemy to its current point: aims its navigation at the
 * point itself or, when the point is within half a unit in the horizontal plane,
 * one unit away towards it (straight ahead when it is almost reached), then moves
 * it.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;
typedef struct Moby { MATRIX4 mat; } Moby;

/* Where the patrolling enemy goes and how long it still waits. */
typedef struct PatrolState {
    VEC3 target;            /* 0x00 */
    float wait;             /* 0x0C */
    unsigned char point;    /* 0x10 */
} PatrolState;

typedef struct StateOwner {
    char pad_00[0xC];
    PatrolState *data;      /* 0x0C */
    Moby *moby;             /* 0x10 */
} StateOwner;

typedef struct VEC2 { float x, y; } VEC2;
typedef struct Navigate { VEC2 target; } Navigate;
struct NavigateParams;

typedef struct EnemyPatrolNavigate {
    int pad_00;
    StateOwner *owner;      /* 0x04 */
    char pad_08[0x10];
    Navigate *navigate;     /* 0x18 */
    const struct NavigateParams *params; /* 0x1C */
    unsigned int flags;     /* 0x20 */
} EnemyPatrolNavigate;

extern float sqrtf(float x);
extern float G_yClampDist;
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby, const struct NavigateParams *params, unsigned int flags, float yClamp);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ void FlatSub(VEC2 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x - b->x; out->y = a->z - b->z; }
static __inline__ void FlatAdd(VEC2 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x + b->x; out->y = a->z + b->z; }
static __inline__ void FlatAddScaled(VEC2 *out, const VEC3 *a, const VEC2 *b, float s) { out->x = a->x + b->x * s; out->y = a->z + b->y * s; }
static __inline__ void Flatten(VEC2 *out, const VEC3 *v) { out->x = v->x; out->y = v->z; }
static __inline__ void Unflatten(VEC3 *out, const VEC2 *v) { out->x = v->x; out->z = v->y; }
static __inline__ float LengthSquared(const VEC2 *v) { return v->x * v->x + v->y * v->y; }

void GoToPoint__19EnemyPatrolNavigate(EnemyPatrolNavigate *self)
{
    PatrolState *state = self->owner->data;
    Moby *moby = self->owner->moby;
    VEC2 delta;
    VEC3 pos;
    float distance;

    FlatSub(&delta, &state->target, &moby->mat.pos);
    distance = LengthSquared(&delta);
    if (distance > 0.25f) {
        Flatten(&self->navigate->target, &state->target);
    } else if (distance > 0.01f) {
        float length = sqrtf(distance);
        float scale = 1.0f / length;

        FlatAddScaled(&self->navigate->target, &moby->mat.pos, &delta, scale);
    } else {
        FlatAdd(&self->navigate->target, &moby->mat.pos, &moby->mat.at);
    }
    Unflatten(&pos, &self->navigate->target);
    pos.y = moby->mat.pos.y;
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, &pos, 1);
    Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(self->navigate, moby, self->params, self->flags, G_yClampDist);
    MOBY_Moved__FP4Moby(moby);
}
