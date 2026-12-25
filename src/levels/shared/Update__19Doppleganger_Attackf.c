/* Update__19Doppleganger_Attackf -- 848 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the doppleganger to its attack position while the enemy controller asks for
 * it, then stops it, turns it towards the player and plays animation 6 or 5.
 * The results of setting the navigation target and of going to it are not used.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;


typedef struct AttackData {
    float angle; /* 0x00 */
    float speed; /* 0x04 */
    float timer; /* 0x08 */
    unsigned char facing; /* 0x0C */
} AttackData;

typedef struct DopplegangerState {
    char pad_00[0x3C];
    unsigned char enemyIndex; /* 0x3C */
} DopplegangerState;

typedef struct Navigate {
    float goalX; /* 0x00 */
    float goalZ; /* 0x04 */
    float field_08;
    float field_0C;
    char pad_10[0xC];
    float field_1C;
    float field_20;
    float field_24;
} Navigate;

typedef struct DopplegangerParams {
    Navigate navigate; /* 0x00 */
    char pad_28[0xC];
    struct Moby *controller; /* 0x34 */
} DopplegangerParams;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward; /* 0x20 */
    char pad_2C[0x4];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x18];
    DopplegangerParams *params; /* 0x54 */
    DopplegangerState *state; /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    AttackData *data; /* 0x0C */
    struct Moby *moby; /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} State;

struct NavigateParams;
struct SpringParams;

extern float G_yClampDist;
extern const struct NavigateParams D_L19_002BA558;
extern const struct SpringParams D_L19_002BA564;
extern float D_L19_003BB508;

extern float sqrtf(float x);
extern int EnemyController_UpdateRanged__FP4MobyUi(Moby *controller, unsigned int index);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby, const struct NavigateParams *params, unsigned int flags, float yClamp);
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC3 *pos, float radius, unsigned int flags);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(void *matrix, float *angle, float *speed, const VEC3 *direction, const struct SpringParams *spring);

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ float DotXZ(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

static __inline__ void Stop(Navigate *navigate)
{
    navigate->field_1C = 0.0f;
    navigate->field_24 = 0.0f;
    navigate->field_20 = 0.0f;
    navigate->field_08 = 0.0f;
    navigate->field_0C = 0.0f;
}

void Update__19Doppleganger_Attackf(State *self, float dt)
{
    AttackData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    DopplegangerParams *params = moby->params;
    DopplegangerState *state = moby->state;
    int phase;
    int anim;
    VEC3 v;

    data->timer -= dt;
    if (data->timer <= 0.0f) {
        data->timer = 0.0f;
    }
    phase = EnemyController_UpdateRanged__FP4MobyUi(params->controller, state->enemyIndex);
    anim = MOBY_GetMobyAnim__FPC4Moby(moby);
    switch (phase) {
    case 1:
        if (data->timer <= 0.0f) {
            if (anim != 6) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 6, 0.125f, 0, 1, 0.0f);
            }
            Set(&v, params->navigate.goalX, 0.0f, params->navigate.goalZ);
            Navigate_SetTargetPos__FP8NavigatePC4VEC3b(&params->navigate, &v, 1);
            Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(
                &params->navigate, moby, &D_L19_002BA558, 0, G_yClampDist);
            GU_DamageBreakables__FPC4VEC3fUi(&moby->pos, 0.5f, 0);
        }
        break;

    case 2:
    case 3:
        if (data->timer <= 0.0f) {
            data->timer = 2.0f;
        }
        Stop(&params->navigate);
        Subtract(&v, ENEMYTARGET_GetTargetPos__FUi(0), &moby->pos);
        Normalize(&v);
        if (data->facing) {
            if (DotXZ(&v, &moby->forward) < Lerp(D_L19_003BB508, 1.0f, -15.0f)) {
                data->facing = 0;
            }
        }
        if (!data->facing) {
            if (anim != 6) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 6, 0.125f, 0, 1, 0.0f);
            }
            GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(
                moby, &data->angle, &data->speed, &v, &D_L19_002BA564);
            if (DotXZ(&v, &moby->forward) >= D_L19_003BB508) {
                data->facing = 1;
            }
        } else if (anim != 5) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 5, 0.125f, 0, 1, 0.0f);
        }
        break;
    }
}
