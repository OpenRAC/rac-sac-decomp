/* Update__20BasicChaseControlledf -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the moby to the navigation target; when no path step was made, turns
 * the moby toward the current enemy target instead. The time step is not used.
 */

struct Moby;


typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SpringParams {
    float stiffness;
    float damping;
} SpringParams;

typedef struct NavigateParams {
    char pad_00[0xC];
    SpringParams turnSpring;  /* 0x0C */
} NavigateParams;

typedef struct Navigate {
    float target[2];         /* 0x00 */
    float turnSpeed;         /* 0x08 */
    float turnAngle;         /* 0x0C */
} Navigate;

typedef struct BasicChaseControlledConfig {
    char pad_00[0x14];
    const NavigateParams *navParams;  /* 0x14 */
} BasicChaseControlledConfig;

typedef struct StateMachine {
    char pad_00[0xC];
    void *data;                /* 0x0C */
    struct Moby *moby;       /* 0x10 */
} StateMachine;

typedef struct BasicChaseControlled {
    int unk_00;
    StateMachine *machine;                     /* 0x04 */
    const void *vtable;                        /* 0x08 */
    Navigate *nav;                             /* 0x0C */
    const BasicChaseControlledConfig *config;  /* 0x10 */
} BasicChaseControlled;

extern float G_yClampDist;
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *nav, struct Moby *moby, const NavigateParams *params, unsigned int flags, float yClamp);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(void *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);
extern void MOBY_Moved__FP4Moby(struct Moby *moby);

void Update__20BasicChaseControlledf(BasicChaseControlled *self, float dt)
{
    struct Moby *moby = self->machine->moby;

    if (Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(self->nav, moby, self->config->navParams, 0, G_yClampDist) == 0) {
        Navigate *nav = self->nav;

        GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(moby, &nav->turnSpeed, &nav->turnAngle, ENEMYTARGET_GetTargetPos__FUi(0), &self->config->navParams->turnSpring);
    }
    MOBY_Moved__FP4Moby(moby);
}
