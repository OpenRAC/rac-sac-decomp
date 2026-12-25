/* Update__9OperaSpewf -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns towards the target. Once it is faced and the timer has run out, runs the
 * projectile attack and, when its animation is over, restarts the timer and the idle
 * animation.
 * The result of the second turn is not used.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

struct SpringParams;

typedef struct EnemyState {
    char pad_00[0x34];
    unsigned int target; /* 0x34 */
} EnemyState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x18];
    EnemyState *state; /* 0x58 */
} Moby;

typedef struct OperaSpewData {
    char pad_00[0x4];
    float turn; /* 0x04 */
    float turnSpeed; /* 0x08 */
    unsigned char facesTarget; /* 0x0C */
} OperaSpewData;

typedef struct StateMachine {
    char pad_00[0xC];
    OperaSpewData *data; /* 0x0C */
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct OperaSpewConfig {
    char pad_00[0x14];
    float period; /* 0x14 */
    unsigned int idleAnim; /* 0x18 */
    const struct SpringParams *turnSpring; /* 0x1C */
} OperaSpewConfig;

typedef struct OperaSpew {
    char pad_00[0x4];
    StateMachine *machine; /* 0x04 */
    char pad_08[0x4];
    const OperaSpewConfig *config; /* 0x0C */
    char pad_10[0x4];
    float timer; /* 0x14 */
} OperaSpew;

extern float GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(MATRIX4 *matrix, float *turn, float *turnSpeed, unsigned int target, const struct SpringParams *spring);
extern void Update__19BasicFireProjectilef(OperaSpew *self, float deltaTime);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void Update__9OperaSpewf(OperaSpew *self, float deltaTime)
{
    const OperaSpewConfig *config = self->config;
    EnemyState *state = self->machine->moby->state;
    OperaSpewData *data = self->machine->data;

    if (!data->facesTarget) {
        if (GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(&self->machine->moby->matrix, &data->turn, &data->turnSpeed, state->target, config->turnSpring) >= 0.99f) {
            data->facesTarget = 1;
        }
    } else {
        if (self->timer <= 0.0f) {
            Update__19BasicFireProjectilef(self, deltaTime);
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->machine->moby, 1)) {
                self->timer = config->period * MobyUtil_GetEnemyAttackDelayCoefficient__Fv();
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, config->idleAnim, 0.125f, 0, 1, 0.0f);
            }
        }
        GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(&self->machine->moby->matrix, &data->turn, &data->turnSpeed, state->target, config->turnSpring);
    }
}
