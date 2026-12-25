/* Update__14GBM_GoToTargetf -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Steers the bot towards its target and blends to the idle or the walk
 * animation, depending on whether the navigation still moves it.
 * The result of setting the target position is not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct Controller Controller;
typedef struct Moby Moby;

struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    MobyType *type;             /* 0x40 */
    char pad_44[0x45 - 0x44];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x54 - 0x46];
    void *params;               /* 0x54 */
    Controller *controller;     /* 0x58 */
};

struct Controller {
    char pad_00[0x88];
    Moby *target;               /* 0x88 */
};

typedef struct StateMachine {
    char pad_00[0x0C];
    void *data;                      /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct GBM_GoToTarget {
    char pad_00[0x04];
    StateMachine *machine;      /* 0x04 */
} GBM_GoToTarget;

struct NavigateParams;

extern const struct NavigateParams D_L20_0023E218;
extern float G_yClampDist;
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(void *navigate, const VEC4 *pos, int now);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(
    void *navigate, Moby *moby, const struct NavigateParams *params, unsigned int flags, float yClamp);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);

void Update__14GBM_GoToTargetf(GBM_GoToTarget *self, float dt)
{
    Moby *moby = self->machine->moby;
    Controller *controller = moby->controller;
    void *navigate = moby->params;
    int moving;

    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &controller->target->pos, 0);
    moving = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(
        navigate, moby, &D_L20_0023E218, 0, G_yClampDist);
    MOBY_Moved__FP4Moby(moby);
    if (moving == 0) {
        if (MOBY_GetMobyAnim__FPC4Moby(moby) != 0) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
        }
    } else {
        if (MOBY_GetMobyAnim__FPC4Moby(moby) != 6) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 6, 0.125f, 0, 1, 0.0f);
        }
    }
}
