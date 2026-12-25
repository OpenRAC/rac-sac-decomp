/* GiantQwarkBlaster_GetTargetPos__FP4MobyP4VEC3 -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gets the position of the blaster's target. Returns 0 when it has none.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct Moby;

typedef struct GiantQwarkBlasterState {
    char pad_00[0x30];
    struct Moby *target; /* 0x30 */
} GiantQwarkBlasterState;

typedef struct Moby {
    char pad_00[0x58];
    GiantQwarkBlasterState *state; /* 0x58 */
} Moby;

extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);

int GiantQwarkBlaster_GetTargetPos__FP4MobyP4VEC3(Moby *moby, VEC3 *out)
{
    Moby *target = moby->state->target;

    if (target == 0)
        return 0;
    MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(target, out, 0, 0);
    return 1;
}
