/* Update__7FireGunf -- 324 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the gun: it turns until it faces the target, fires until the animation ends,
 * waits a second and turns again. The gun follows its target in every phase.
 * The result of the last facing test is not used, only the cosine it hands back.
 */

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

typedef struct FireGunState {
    char pad_000[0x28];
    struct TriggerCollection *triggers; /* 0x028 */
    char pad_02C[0x8];
    unsigned int targetIndex; /* 0x034 */
    char pad_038[0xE4];
    float timeSinceFire; /* 0x11C */
} FireGunState;

typedef struct FireGunParams {
    char pad_00[0x8];
    float turnAngle; /* 0x08 */
    float turnSpeed; /* 0x0C */
} FireGunParams;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x14];
    struct FireGunParams *params; /* 0x54 */
    FireGunState *state; /* 0x58 */
} Moby;

typedef struct FireGunData {
    char pad_00[0x4];
    int phase; /* 0x04 */
    float timer; /* 0x08 */
} FireGunData;

typedef struct StateMachine {
    char pad_00[0xC];
    FireGunData *data; /* 0x0C */
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct FireGun {
    char pad_00[0x4];
    StateMachine *machine; /* 0x04 */
} FireGun;

typedef struct SpringParams SpringParams;

extern const SpringParams D_L23_0024436C;

extern int IsFacingPlayer__7FireGunPf(FireGun *self, float *cosine);
extern void SwitchToFire__7FireGun(FireGun *self);
extern void SwitchToTurn__7FireGunf(FireGun *self, float cosine);
extern void Update__19BasicFireProjectilef(FireGun *self, float deltaTime);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(MATRIX4 *matrix, float *angle, float *speed, unsigned int targetIndex, const SpringParams *spring);

void Update__7FireGunf(FireGun *self, float deltaTime)
{
    FireGunData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    FireGunParams *params = moby->params;
    FireGunState *state = moby->state;

    if (data->phase == 0) {
        if (IsFacingPlayer__7FireGunPf(self, 0)) {
            SwitchToFire__7FireGun(self);
        }
    } else if (data->phase == 1) {
        Update__19BasicFireProjectilef(self, deltaTime);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
            data->timer = 0.0f;
            data->phase = 2;
        }
    } else if (data->phase == 2) {
        data->timer += 1.0f / 25.0f;
        if (data->timer >= 1.0f) {
            float cosine;

            IsFacingPlayer__7FireGunPf(self, &cosine);
            SwitchToTurn__7FireGunf(self, cosine);
        }
    }
    GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(&moby->matrix, &params->turnAngle, &params->turnSpeed, state->targetIndex, &D_L23_0024436C);
}
