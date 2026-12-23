/* Update__7CPChasef -- 1276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the chase: walks towards the target, then turns to it, attacks and
 * waits for the next attack while the target stays in reach.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct Navigate {
    char pad_00[0x8];
    VEC2 turnVelocity; /* 0x08 */
    char pad_10[0x24];
} Navigate;

typedef struct EnemyParams {
    Navigate navigate; /* 0x00 */
    struct Moby *controller; /* 0x34 */
} EnemyParams;

typedef struct EnemyState {
    char pad_000[0x10C];
    unsigned int chaseId; /* 0x10C */
    unsigned int targetId; /* 0x110 */
} EnemyState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x5];
    unsigned char mode; /* 0x45 */
    char pad_46[0xE];
    EnemyParams *params; /* 0x54 */
    EnemyState *state; /* 0x58 */
} Moby;

typedef struct ChaseData {
    char pad_00[0x4];
    unsigned char phase; /* 0x04 */
} ChaseData;

typedef struct StateOwner {
    char pad_00[0xC];
    ChaseData *data; /* 0x0C */
    Moby *moby; /* 0x10 */
} StateOwner;

typedef struct CPChase {
    char pad_00[0x4];
    StateOwner *owner; /* 0x04 */
    char pad_08[0x4];
    float timer; /* 0x0C */
} CPChase;

typedef struct PLAYER {
    MATRIX4 matrix; /* 0x00 */
} PLAYER;

typedef struct EnemyStats {
    char pad_00[0x8];
    unsigned int damage; /* 0x08 */
} EnemyStats;

struct NavigateParams;
struct SpringParams;

extern PLAYER *g_pActivePlayer;
extern float G_yClampDist;
extern const struct NavigateParams D_L27_002425F8;
extern const struct NavigateParams D_L27_002425B8;
extern const struct SpringParams D_L27_002425E8;
extern const float D_L27_002425A8[];
extern const EnemyStats D_L27_00242658[];

extern float sqrtf(float x);
extern int EnemyController_UpdateChase__FP4MobyUi(Moby *controller, unsigned int chaseId);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby, const struct NavigateParams *params, unsigned int flags, float yClamp);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern const VEC4 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern void GU_RotateAboutYSafe__FP7MATRIX4P4VEC2RC4VEC2RC12SpringParams(MATRIX4 *m, VEC2 *velocity, const VEC2 *direction, const struct SpringParams *spring);
extern int GU_DamageTarget__FPC7MATRIX4Uifff(const MATRIX4 *m, unsigned int targetId, float height, float range2, float threshold);
extern int ENEMYSTATS_DamageTarget__FUiUiUiP4VEC4T3P4Moby(unsigned int targetId, unsigned int damage, unsigned int source, VEC4 *pos, VEC4 *direction, Moby *moby);

static __inline__ float DistanceSquaredXZ(const VEC4 *a, const VEC4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

/* Normalizes a vector and returns the length it had. */
static __inline__ float Normalize2(VEC2 *v)
{
    float one = 1.0f;
    float scale = v->x * v->x + v->y * v->y;
    float length;

    if (scale < 9.5367431640625e-07f) {
        return 0.0f;
    }
    length = sqrtf(scale);
    scale = one / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    return length;
}

/* Horizontal direction from one point to another. */
static __inline__ void DirectionXZ(VEC2 *out, const VEC4 *to, const VEC4 *from)
{
    out->x = to->x - from->x;
    out->y = to->z - from->z;
    Normalize2(out);
}

/* Follows the answer of the group's controller; an attack is never cut short. */
static __inline__ void ApplyChaseResult(ChaseData *data, int chase)
{
    if (chase == 2) {
        data->phase = 1;
    } else if (chase == 3) {
        if (data->phase != 1) {
            data->phase = 2;
        }
    } else if (chase == 1) {
        if (data->phase != 1) {
            data->phase = 0;
        }
    }
}

void Update__7CPChasef(CPChase *self, float deltaTime)
{
    Moby *moby = self->owner->moby;
    ChaseData *data = self->owner->data;
    EnemyParams *params = moby->params;
    EnemyState *state = moby->state;
    int chase = EnemyController_UpdateChase__FP4MobyUi(params->controller, state->chaseId);

    if (moby->mode == 3 && DistanceSquaredXZ(&g_pActivePlayer->matrix.pos, &moby->matrix.pos) <= 25.0f) {
        data->phase = 1;
    } else {
        ApplyChaseResult(data, chase);
    }

    if (data->phase == 0) {
        int moving = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(
            &params->navigate, moby, moby->mode == 3 ? &D_L27_002425F8 : &D_L27_002425B8, 4, G_yClampDist);

        MOBY_Moved__FP4Moby(moby);
        if (!moving) {
            if (MOBY_GetMobyAnim__FPC4Moby(moby) != 0) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
            }
        } else {
            if (MOBY_GetMobyAnim__FPC4Moby(moby) != 6) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 6, 0.125f, 0, 1, 0.0f);
            }
        }
    } else if (data->phase == 1) {
        int anim = MOBY_GetMobyAnim__FPC4Moby(moby);
        VEC2 direction;

        if (anim == 6) {
            DirectionXZ(&direction, ENEMYTARGET_GetTargetPos__FUi(state->targetId), &moby->matrix.pos);
            GU_RotateAboutYSafe__FP7MATRIX4P4VEC2RC4VEC2RC12SpringParams(
                &moby->matrix, &params->navigate.turnVelocity, &direction, &D_L27_002425E8);
            if (direction.x * moby->matrix.forward.x + direction.y * moby->matrix.forward.z >= 0.99f) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 11, 0.125f, 0, 1, 0.0f);
            }
        } else if (anim == 11) {
            float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

            if (time >= 0.7f && time <= 0.766666651f) {
                if (GU_DamageTarget__FPC7MATRIX4Uifff(
                        &moby->matrix, state->targetId, 3.0f, moby->mode == 3 ? 49.0f : 12.25f, 0.5f)) {
                    ENEMYSTATS_DamageTarget__FUiUiUiP4VEC4T3P4Moby(
                        state->targetId, D_L27_00242658[moby->mode].damage, 0xEEE71937,
                        &moby->matrix.pos, &moby->matrix.forward, moby);
                }
            }
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
                self->timer = 0.0f;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, self->timer);
                data->phase = 2;
            }
        } else if (anim == 0) {
            DirectionXZ(&direction, ENEMYTARGET_GetTargetPos__FUi(state->targetId), &moby->matrix.pos);
            GU_RotateAboutYSafe__FP7MATRIX4P4VEC2RC4VEC2RC12SpringParams(
                &moby->matrix, &params->navigate.turnVelocity, &direction, &D_L27_002425E8);
            if (self->timer >= D_L27_002425A8[moby->mode] * MobyUtil_GetEnemyAttackDelayCoefficient__Fv()) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 11, 0.125f, 0, 1, 0.0f);
            }
        }
    } else if (data->phase == 2) {
        if (MOBY_GetMobyAnim__FPC4Moby(moby) != 0) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
        }
    }
}
