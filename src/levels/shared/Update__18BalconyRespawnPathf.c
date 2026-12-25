/* Update__18BalconyRespawnPathf -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the enemy along the respawn path: when the first point is reached or
 * the way is blocked, it goes on to the end point, and after that the path is done.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;
typedef struct Navigate Navigate;
typedef struct NavigateParams NavigateParams;
typedef struct Moby Moby;

typedef struct StateMachine {
    char pad_00[0x04];
    void *active;         /* 0x04 */
    char pad_08[0x04];
    void *data; /* 0x0C */
    Moby *moby;           /* 0x10 */
} StateMachine;

typedef struct BalconyRespawnPath {
    char pad_00[0x04];
    StateMachine *machine;        /* 0x04 */
    char pad_08[0x04];
    Navigate *navigate;           /* 0x0C */
    const NavigateParams *params; /* 0x10 */
    unsigned int anim;            /* 0x14 */
    VEC3 target;                  /* 0x18 */
    const Moby *balcony;          /* 0x24 */
    unsigned char leaving;        /* 0x28 */
    unsigned char done;           /* 0x29 */
} BalconyRespawnPath;

extern float G_yClampDist;
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby, const NavigateParams *params, unsigned int flags, float yClamp);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);

void Update__18BalconyRespawnPathf(BalconyRespawnPath *self, float dt)
{
    int result = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(self->navigate, self->machine->moby, self->params, 0, G_yClampDist);

    if (result == 0 || result == 2) {
        if (!self->leaving) {
            self->leaving = 1;
            Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, &self->target, 0);
        } else {
            self->done = 1;
        }
    }
}
