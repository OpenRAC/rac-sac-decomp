/* Update__17ChuuninFireBreathf -- 556 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the fire breath: after a short wait the enemy turns with the player
 * while the jet grows to its full length, then rests before the next breath.
 * The enemy leaves the state when the player gets too far away. The value that
 * the turn towards the player returns is not used.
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

typedef struct State {
    int unk_00; /* 0x00 */
    struct StateMachine *machine; /* 0x04 */
    const void *vtbl; /* 0x08 */
} State;

typedef struct StateMachine {
    char pad_00[0x4];
    State *current; /* 0x04 */
    char pad_08[0x4];
    void *data; /* 0x0C */
    struct Moby *moby; /* 0x10 */
} StateMachine;

typedef struct ChuuninFireBreathData {
    float length; /* 0x00 */
    float timer; /* 0x04 */
    VEC2 turn; /* 0x08, angle and speed */
    unsigned char waiting; /* 0x10 */
} ChuuninFireBreathData;

typedef struct ChuuninContent {
    char pad_00[0x20];
    StateMachine machine; /* 0x20 */
    char pad_34[0x14];
    State reposition; /* 0x48 */
} ChuuninContent;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x18];
    ChuuninContent *state; /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x2A4];
    unsigned int targetIndex; /* 0x2A4 */
} PLAYER;

struct SpringParams;

extern PLAYER *g_pActivePlayer;
extern const struct SpringParams D_L04_00288ECC;

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);
extern float GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(MATRIX4 *mtx, float *angle, float *speed,
                                                                      unsigned int target,
                                                                      const struct SpringParams *params);

static __inline__ float DistanceSquaredXZ(const VEC3 *a, const VEC4 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return x * x + z * z;
}

void Update__17ChuuninFireBreathf(State *self, float deltaTime)
{
    Moby *moby = self->machine->moby;
    ChuuninFireBreathData *data = self->machine->data;
    ChuuninContent *state = moby->state;
    int anim = MOBY_GetMobyAnim__FPC4Moby(moby);

    if (DistanceSquaredXZ(ENEMYTARGET_GetTargetPos__FUi(g_pActivePlayer->targetIndex), &moby->matrix.pos) >= 6.25f) {
        SetActiveState__12StateMachineP5State(&state->machine, &state->reposition);
        return;
    }
    if (anim == 3) {
        if (data->waiting) {
            data->timer += MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv() * (1.0f / 25.0f);
            if (data->timer >= 1.0f) {
                data->waiting = 0;
                data->timer = 0.0f;
            }
        } else {
            data->length += 0.2f;
            if (data->length > 2.0f) {
                data->length = 2.0f;
            }
            GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(&moby->matrix, &data->turn.x, &data->turn.y,
                                                                     0, &D_L04_00288ECC);
            data->timer += 1.0f / 25.0f;
            if (data->timer >= 3.5f) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 8, 0.125f, 0, 1, 0.0f);
                data->timer = 0.0f;
            }
        }
    } else {
        data->length = 0.0f;
        if (anim == 1) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
                data->waiting = 1;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 3, 0.125f, 0, 1, 0.0f);
                data->timer = 0.0f;
            }
        } else {
            data->timer += 1.0f / 25.0f;
            if (data->timer >= 1.5f) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 1, 0.125f, 0, 1, 0.0f);
                data->timer = 0.0f;
            }
        }
    }
    MOBY_Moved__FP4Moby(moby);
}
