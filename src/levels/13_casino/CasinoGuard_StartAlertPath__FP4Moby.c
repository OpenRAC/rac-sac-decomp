/* CasinoGuard_StartAlertPath__FP4Moby -- 456 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends an alerted guard along his alert path. If he has two of them, he takes
 * the one that passes closer to him.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

struct Curve;
struct EnemyPatrolConfig;
struct NavigateParams;

typedef struct EnemyPatrol {
    char pad_00[4];
} EnemyPatrol;

/* The guard's parameters begin with those of his navigation. */
typedef struct CasinoGuardParams {
    char pad_00[0x44];
    unsigned char field_44;         /* 0x44 */
    char pad_45[0xD];
    unsigned char active;           /* 0x52 */
    char pad_53[5];
    struct Curve *alertPath;        /* 0x58 */
    struct Curve *otherAlertPath;   /* 0x5C */
} CasinoGuardParams;

typedef struct CasinoGuardState {
    char pad_000[0x10C];
    EnemyPatrol patrol;             /* 0x10C */
} CasinoGuardState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    CasinoGuardParams *params;      /* 0x54 */
    CasinoGuardState *state;        /* 0x58 */
} Moby;

extern const struct EnemyPatrolConfig D_L13_0029CB20;
extern const struct NavigateParams D_L13_0029CA98;

extern float sqrtf(float x);
extern int GU_ClosestPointOnPathToPoint__FP4VEC3PC5CurvePC4VEC3PiPfT2PCf(VEC3 *out, const struct Curve *curve, const VEC3 *point, int *segment, float *fraction, const VEC3 *a, const float *b);
extern void Init__19EnemyPatrolNavigatePC17EnemyPatrolConfigP5CurveP8NavigatePC14NavigateParamsUiP4Moby(EnemyPatrol *self, const struct EnemyPatrolConfig *config, struct Curve *curve, void *navigate, const struct NavigateParams *params, unsigned int flags, Moby *moby);
extern void CasinoGuard_StartPath__FP4Moby(Moby *self);

static __inline__ float Distance(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return sqrtf(x * x + y * y + z * z);
}

void CasinoGuard_StartAlertPath__FP4Moby(Moby *self)
{
    CasinoGuardParams *params = self->params;
    CasinoGuardState *state = self->state;
    struct Curve *path = params->alertPath;

    if (params->otherAlertPath != 0) {
        VEC3 closest;
        VEC3 otherClosest;
        int segment;
        float fraction;
        float distance;

        GU_ClosestPointOnPathToPoint__FP4VEC3PC5CurvePC4VEC3PiPfT2PCf(&closest, path, &self->pos, &segment, &fraction, 0, 0);
        GU_ClosestPointOnPathToPoint__FP4VEC3PC5CurvePC4VEC3PiPfT2PCf(&otherClosest, params->otherAlertPath, &self->pos, &segment, &fraction, 0, 0);
        distance = Distance(&self->pos, &closest);
        if (Distance(&self->pos, &otherClosest) < distance)
            path = params->otherAlertPath;
    }
    params->field_44 = 0;
    if (!params->active) {
        params->active = 1;
        Init__19EnemyPatrolNavigatePC17EnemyPatrolConfigP5CurveP8NavigatePC14NavigateParamsUiP4Moby(
            &state->patrol, &D_L13_0029CB20, path, params, &D_L13_0029CA98, 0, 0);
    }
    CasinoGuard_StartPath__FP4Moby(self);
}
