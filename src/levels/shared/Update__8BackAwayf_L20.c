/* Update__8BackAwayf -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Update of the state in which an enemy backs away: counts the timer down, turns towards the
 * target, changes the speed smoothly (corrected for the length of the frame) and moves backwards along the floor.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct MATRIX4 {
    VEC4 right;                         /* 0x00 */
    VEC4 up;                            /* 0x10 */
    VEC4 forward;                       /* 0x20 */
    VEC4 pos;                           /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
} Moby;

typedef struct SpringParams { float stiffness, damping; } SpringParams;

typedef struct NavigateParams {
    float accel;                        /* 0x00 */
    float decel;                        /* 0x04 */
    float maxAccel;                     /* 0x08 */
    SpringParams turn;                  /* 0x0C */
    char pad_14[4];
    float speed;                        /* 0x18 */
} NavigateParams;

typedef struct BackAwayConfig {
    unsigned int anim;                  /* 0x00 */
    int duration;                       /* 0x04 */
    const NavigateParams *navigate;     /* 0x08 */
} BackAwayConfig;

typedef struct Navigate {
    char pad_00[8];
    float turn;                         /* 0x08 */
    float turnVelocity;                 /* 0x0C */
    char pad_10[0xC];
    float speed;                        /* 0x1C */
    float accel;                        /* 0x20 */
} Navigate;

typedef struct BackAwayData {
    int timer;                          /* 0x00 */
} BackAwayData;

typedef struct StateMachine {
    char pad_00[0xC];
    BackAwayData *data;                 /* 0x0C */
    Moby *moby;                         /* 0x10 */
} StateMachine;

typedef struct BackAway {
    int unk_00;
    StateMachine *machine;              /* 0x04 */
    int unk_08;
    Navigate *navigate;                 /* 0x0C */
    const BackAwayConfig *config;       /* 0x10 */
} BackAway;

extern float GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(
    MATRIX4 *mtx, float *angle, float *velocity, unsigned int target, const SpringParams *spring);
extern void GU_AccelDescelFrameCorrect__FPffT0fff(float *position, float target, float *velocity, float acceleration, float damping, float limit);
extern int Navigate_TransAlongFloor__FP8NavigateP7MATRIX4PC4VEC3fUi(
    Navigate *navigate, MATRIX4 *mtx, const VEC3 *dir, float speed, unsigned int flags);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ void Negate(VEC3 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

void Update__8BackAwayf(BackAway *self)
{
    Moby *moby = self->machine->moby;
    VEC3 back;

    self->machine->data->timer--;
    GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(
        &moby->matrix, &self->navigate->turn, &self->navigate->turnVelocity, 0, &self->config->navigate->turn);
    GU_AccelDescelFrameCorrect__FPffT0fff(&self->navigate->speed, self->config->navigate->speed, &self->navigate->accel,
        self->config->navigate->accel, self->config->navigate->decel, self->config->navigate->maxAccel);
    Negate(&back, &moby->matrix.forward);
    Navigate_TransAlongFloor__FP8NavigateP7MATRIX4PC4VEC3fUi(self->navigate, &moby->matrix, &back, self->navigate->speed, 0);
    MOBY_Moved__FP4Moby(moby);
}
