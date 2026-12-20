/* PorkBomb_ProxDetect__FPC4VEC3f -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns nonzero when any moby lies within the proximity sphere
 * around the given position.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1649F0.c.
 */

struct Moby;
struct VEC3;

extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(struct Moby **mobys, int max, const struct VEC3 *center, float radius, int a4, int a5, int a6, int a7);

int PorkBomb_ProxDetect__FPC4VEC3f(const struct VEC3 *center, float radius)
{
    struct Moby *mobys[16];
    int count;

    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(mobys, 16, center, radius, 0x129, 0x101, 2, 1);
    return count > 0;
}
