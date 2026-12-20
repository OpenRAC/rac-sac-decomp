/* Navigate_GoToPoint__FP8NavigateP4MobyPC4VEC3PC14NavigateParamsUif -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Dispatches on the navigator's movement mode: floor or fall movement, or,
 * while landing, switches to fall mode once the moby's animation has run long
 * enough. Returns -1 for an unknown mode.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_02FF10.c.
 */
typedef struct VEC3 VEC3;
typedef struct MATRIX4 MATRIX4;
typedef struct Moby Moby;

typedef struct NavigateParams {
    char pad_00[0x28];
    float landTime_28; /* 0x28 */
} NavigateParams;

typedef struct Navigate {
    char pad_00[0x31];
    unsigned char mode_31; /* 0x31 */
} Navigate;

extern int Navigate_GoToPointFloor__FP8NavigateP7MATRIX4PC4VEC3PC14NavigateParamsUif(Navigate *self, MATRIX4 *mtx, const VEC3 *target, const NavigateParams *params, unsigned int flags, float amount);
extern int Navigate_GoToPointFall__FP8NavigateP7MATRIX4PC4VEC3PC14NavigateParamsUi(Navigate *self, MATRIX4 *mtx, const VEC3 *target, const NavigateParams *params, unsigned int flags);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);

unsigned int Navigate_GoToPoint__FP8NavigateP4MobyPC4VEC3PC14NavigateParamsUif(Navigate *self, Moby *moby, const VEC3 *target, const NavigateParams *params, unsigned int flags, float amount)
{
    unsigned int m;
    float v;

    m = self->mode_31;
    if (m == 0 || m == 3) {
        return Navigate_GoToPointFloor__FP8NavigateP7MATRIX4PC4VEC3PC14NavigateParamsUif(self, (MATRIX4 *)moby, target, params, flags, amount);
    }
    if (m == 1) {
        return Navigate_GoToPointFall__FP8NavigateP7MATRIX4PC4VEC3PC14NavigateParamsUi(self, (MATRIX4 *)moby, target, params, flags);
    }
    if (m == 2) {
        v = MOBY_GetMobyAnimTime__FPC4Moby(moby);
        if (params->landTime_28 <= v) {
            self->mode_31 = 1;
        }
        return 1;
    }
    return -1;
}
