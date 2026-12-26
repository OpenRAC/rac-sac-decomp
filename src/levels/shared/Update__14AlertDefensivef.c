/* Update__14AlertDefensivef -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the defensive state: walks to the post, turns towards the last known
 * target position and then holds the guard animation.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct SpringParams {
    float stiffness;                /* 0x00 */
    float damping;                  /* 0x04 */
} SpringParams;

typedef struct NavigateParams {
    char pad_00[0xC];
    SpringParams turnSpring;        /* 0x0C */
} NavigateParams;

typedef struct Navigate {
    char pad_00[8];
    float turnSpeed;                /* 0x08 */
    float turnAngle;                /* 0x0C */
} Navigate;

struct Alert_Config;

typedef struct Alert_Data {
    char pad_00[8];
    float targetX;                  /* 0x08 */
    float targetZ;                  /* 0x0C */
} Alert_Data;

typedef struct AlertDefensiveConfig {
    unsigned int moveAnim;          /* 0x00 */
    unsigned int guardAnim;         /* 0x04 */
    NavigateParams *navigateParams; /* 0x08 */
} AlertDefensiveConfig;

typedef struct AlertDetection {
    Alert_Data *data;               /* 0x00 */
    struct Alert_Config *config;    /* 0x04 */
    Moby *sensor;                   /* 0x08 */
} AlertDetection;

/* What the state is doing: walking to its post, turning, or on guard. */
typedef struct AlertDefensiveData {
    int phase;                      /* 0x00 */
} AlertDefensiveData;

typedef struct StateMachine {
    char pad_00[0xC];
    AlertDefensiveData *stateData;  /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct AlertDefensive {
    int field_00;
    StateMachine *machine;          /* 0x04 */
    int field_08;
    AlertDefensiveConfig *config;   /* 0x0C */
    AlertDetection *detection;      /* 0x10 */
    Navigate *navigate;             /* 0x14 */
    Moby *posts;                    /* 0x18 */
    unsigned char detects;          /* 0x1C */
} AlertDefensive;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern float G_yClampDist;
extern int Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(Moby *sensor, Moby *moby, const struct Alert_Config *config, Alert_Data *data, const Moby *matrix, unsigned int level);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby, const NavigateParams *params, unsigned int flags, float yClamp);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(Moby *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);

void Update__14AlertDefensivef(AlertDefensive *self, float dt)
{
    AlertDefensiveData *state = self->machine->stateData;
    Moby *moby = self->machine->moby;

    if (self->detects) {
        Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(
            self->detection->sensor, moby, self->detection->config, self->detection->data, moby, 2);
    }
    if (state->phase == 0) {
        if (Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(
                self->navigate, moby, self->config->navigateParams, 0, G_yClampDist) == 0) {
            state->phase = 1;
        }
        MOBY_Moved__FP4Moby(moby);
    } else if (state->phase == 1) {
        const Alert_Data *data = self->detection->data;
        VEC3 target;

        target.x = data->targetX;
        target.z = data->targetZ;
        target.y = moby->pos.y;
        if (GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(
                moby, &self->navigate->turnSpeed, &self->navigate->turnAngle, &target,
                &self->config->navigateParams->turnSpring) >= 0.99f) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->guardAnim, 0.125f, 0, 1, 0.0f);
            state->phase = 2;
        }
        MOBY_Moved__FP4Moby(moby);
    }
}
