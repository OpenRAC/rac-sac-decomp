/* JackHat_CalcPath__FP4MobyPC4VEC3PC4VEC2T2 -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the target position of the moby into a local vector, then runs the
 * path calculation with that position in place of the fourth argument.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_013708.c.
 */
typedef struct Vec3 { float x, y, z; } Vec3;
typedef struct Vec2 { float x, y; } Vec2;
struct Moby;

extern void JackHat_GetTargetPos__FP4MobyP4VEC3(struct Moby *moby, Vec3 *out);
extern void JackHat_CalcPath__FP4MobyPC4VEC3PC4VEC2T1T2(struct Moby *moby, Vec3 *a, Vec2 *b, Vec3 *target, Vec2 *c);

void JackHat_CalcPath__FP4MobyPC4VEC3PC4VEC2T2(struct Moby *moby, Vec3 *a, Vec2 *b, Vec2 *c)
{
    Vec3 target;

    JackHat_GetTargetPos__FP4MobyP4VEC3(moby, &target);
    JackHat_CalcPath__FP4MobyPC4VEC3PC4VEC2T1T2(moby, a, b, &target, c);
}
