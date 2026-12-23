/* Arena_NavigateGoToPoint__FPfP4MobyP8NavigatePC14NavigateParamsPC9NavSpringPC10SlowMotionP9MobyMover -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves an arena enemy toward its navigation target with its parameters adjusted for
 * slow motion, and lets it sink onto lower ground with a damped spring.
 */

typedef struct Moby Moby;

typedef void (*MovedFn)(Moby *self);

typedef struct CollisionInfo {
    char pad_00[0x28];
    MovedFn moved;                  /* 0x28 */
} CollisionInfo;

typedef struct MobyType {
    char pad_00[0x10];
    CollisionInfo *collision;       /* 0x10 */
} MobyType;

struct Moby {
    char pad_00[0x34];
    float height;                   /* 0x34 */
    char pad_38[8];
    MobyType *type;                 /* 0x40 */
};

typedef struct NavigateParams {
    char pad_00[0x30];
} NavigateParams;

typedef struct NavSpring {
    float stiffness;                /* 0x00 */
    float damping;                  /* 0x04 */
} NavSpring;

typedef struct Navigate Navigate;
typedef struct SlowMotion SlowMotion;
typedef struct MobyMover MobyMover;

extern int G_levelId;
extern void func_L03_1559D0(const NavigateParams *params, const SlowMotion *slowMotion, NavigateParams *out);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby, const NavigateParams *params, unsigned int flags, float yClamp);
extern void Arena_FindMoverMoby__FP4MobyP9MobyMover(Moby *moby, MobyMover *mover);

int Arena_NavigateGoToPoint__FPfP4MobyP8NavigatePC14NavigateParamsPC9NavSpringPC10SlowMotionP9MobyMover(float *fallSpeed, Moby *moby, Navigate *navigate, const NavigateParams *params, const NavSpring *spring, const SlowMotion *slowMotion, MobyMover *mover)
{
    NavigateParams scaled;
    MobyType *type;
    float oldHeight;
    float yClamp;
    float height;
    int result;

    func_L03_1559D0(params, slowMotion, &scaled);
    oldHeight = moby->height;
    yClamp = 2.0f;
    if (G_levelId == 21) {
        yClamp = 0.4f;
    }
    result = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(navigate, moby, &scaled, 0, yClamp);
    Arena_FindMoverMoby__FP4MobyP9MobyMover(moby, mover);
    type = moby->type;
    if (type->collision->moved != 0) {
        type->collision->moved(moby);
    }
    height = moby->height;
    if (height < oldHeight) {
        float drop = oldHeight - height;
        float speed = (*fallSpeed + drop * spring->stiffness) * spring->damping;
        float rest = speed + drop * spring->damping;

        *fallSpeed = speed - rest * spring->stiffness;
        moby->height = rest + height;
    }
    return result;
}
