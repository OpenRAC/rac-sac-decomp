/* Update__23Doppleganger_ReturnHomef -- 712 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks home while the feet of the walk push off, then turns to the home
 * orientation and settles exactly on it.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x14];
    struct DopplegangerParams *params;      /* 0x54 */
    struct DopplegangerState *state;        /* 0x58 */
} Moby;

typedef struct Navigate {
    char pad_00[0x34];
    Moby *controller;                       /* 0x34 */
} Navigate;

typedef struct DopplegangerParams {
    Navigate navigate;                      /* 0x00 */
} DopplegangerParams;

typedef struct DopplegangerState {
    char pad_00[0x5C];
    VEC4 homeRight;                         /* 0x5C */
    VEC4 homeForward;                       /* 0x6C */
    VEC4 homeUp;                            /* 0x7C */
    VEC4 homePos;                           /* 0x8C */
    unsigned char awayFromHome;             /* 0x9C */
} DopplegangerState;

typedef struct SpringParams {
    float field_00, field_04, field_08;
} SpringParams;

typedef struct NavigateParams {
    char pad_00[0xC];
    SpringParams turn;                      /* 0x0C */
} NavigateParams;

typedef struct ReturnHomeData {
    float turnSpeed;                        /* 0x00 */
    float turnAngle;                        /* 0x04 */
    unsigned int substate;                  /* 0x08 */
} ReturnHomeData;

typedef struct StateMachine {
    char pad_00[0xC];
    ReturnHomeData *data;                   /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct ReturnHomeConfig {
    unsigned int moveAnim;                  /* 0x00 */
    unsigned int field_04;                  /* 0x04 */
    const NavigateParams *move;             /* 0x08 */
} ReturnHomeConfig;

typedef struct Doppleganger_ReturnHome {
    const void *vtable;                     /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[4];
    const ReturnHomeConfig *config;         /* 0x0C */
} Doppleganger_ReturnHome;

extern float G_yClampDist;
extern float D_L19_003BB4F8;
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby, const NavigateParams *params, unsigned int flags, float yClamp);
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC4 *pos, float radius, unsigned int flags);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(void *matrix, float *speed, float *angle, const VEC4 *direction, const SpringParams *spring);
extern void ChangeSubstate__23Doppleganger_ReturnHomeUi(Doppleganger_ReturnHome *self, unsigned int substate);

static __inline__ float DotXZ(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ void CopyVector(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void Update__23Doppleganger_ReturnHomef(Doppleganger_ReturnHome *self, float dt)
{
    Moby *moby = self->machine->moby;
    ReturnHomeData *data = self->machine->data;
    DopplegangerParams *params = moby->params;
    DopplegangerState *state = moby->state;
    float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

    switch (data->substate) {
    case 0:
        if (self->config->moveAnim != 2
            || (time >= 0.5f && time <= 22.0f / 30.0f)
            || (time >= 47.0f / 30.0f && time <= 1.8f)) {
            if (!Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(&params->navigate, moby, self->config->move, 0, G_yClampDist)) {
                ChangeSubstate__23Doppleganger_ReturnHomeUi(self, 1);
                break;
            }
        }
        GU_DamageBreakables__FPC4VEC3fUi(&moby->pos, 0.5f, 0);
        GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.2f, 0, 1);
        break;
    case 1:
        if (self->config->moveAnim != 2
            || (time >= 0.5f && time <= 22.0f / 30.0f)
            || (time >= 47.0f / 30.0f && time <= 1.8f)) {
            GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(moby, &data->turnSpeed, &data->turnAngle,
                &state->homeUp, &self->config->move->turn);
            if (DotXZ(&state->homeUp, &moby->up) >= D_L19_003BB4F8) {
                CopyVector(&moby->up, &state->homeUp);
                CopyVector(&moby->right, &state->homeRight);
                CopyVector(&moby->forward, &state->homeForward);
                state->awayFromHome = 0;
            }
        }
        break;
    }
}
