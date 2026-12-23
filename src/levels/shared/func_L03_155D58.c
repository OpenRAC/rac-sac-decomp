/* func_L03_155D58 -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a moby along its navigation path towards a point, runs the terrain
 * callback of its class, and smooths the resulting change of height with a
 * damped spring whose speed is kept by the caller.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

struct Moby;

typedef struct MobyFuncs {
    char pad_00[0x28];                  /* 0x00 */
    void (*unk_28)(struct Moby *moby);  /* 0x28 */
} MobyFuncs;

typedef struct MobyType {
    char pad_00[0x10];          /* 0x00 */
    MobyFuncs *funcs;           /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];          /* 0x00 */
    VEC4 pos;                   /* 0x30 */
    MobyType *type;             /* 0x40 */
} Moby;

typedef struct Navigate Navigate;
typedef struct MobyMover MobyMover;

typedef struct NavigateParams {
    char pad_00[0x30];
} NavigateParams;

typedef struct SpringParams {
    float stiffness;            /* 0x00 */
    float step;                 /* 0x04 */
} SpringParams;

extern void func_L03_1559D0(void *source, void *arg, NavigateParams *params);
extern int Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(Navigate *self, VEC4 *pos, VEC2 *dir, const NavigateParams *params, unsigned int flags);
extern void Arena_FindMoverMoby__FP4MobyP9MobyMover(Moby *moby, MobyMover *mover);

static __inline__ void Spring(float *value, float *speed, float target, const SpringParams *spring)
{
    float current = *value;
    float delta = target - current;
    float v = (*speed + delta * spring->stiffness) * spring->step;
    float move = v + delta * spring->step;

    *speed = v - move * spring->stiffness;
    *value = move + current;
}

int func_L03_155D58(float *speed, Moby *moby, Navigate *nav, VEC2 *dir, void *source, const SpringParams *spring, void *arg, MobyMover *mover)
{
    NavigateParams params;
    float height;
    int result;

    func_L03_1559D0(source, arg, &params);
    height = moby->pos.y;
    result = Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(nav, &moby->pos, dir, &params, 0);
    Arena_FindMoverMoby__FP4MobyP9MobyMover(moby, mover);
    if (moby->type->funcs->unk_28 != 0) {
        moby->type->funcs->unk_28(moby);
    }
    Spring(&moby->pos.y, speed, height, spring);
    return result;
}
