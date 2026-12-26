/* MineBouncer_ProxDetect__FPC4VEC3f -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether any moby lies inside the detection sphere around the given position.
 */

typedef struct Vec3 {
    float x, y, z;
} Vec3;

struct Moby;
extern struct Moby *MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi(const Vec3 *pos, float radius, int kind, int a, int b, int c, unsigned int d);

int MineBouncer_ProxDetect__FPC4VEC3f(const Vec3 *pos, float radius)
{
    return MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi(pos, radius, 0x69, 1, 2, 1, 0) != 0;
}
