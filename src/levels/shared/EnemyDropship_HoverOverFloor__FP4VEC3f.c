/* EnemyDropship_HoverOverFloor__FP4VEC3f -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Raises or lowers a world position until it hovers at the given height over the floor
 * of its track section; returns 0 when there is no floor below. The
 * answer whether the position lies in a neighbouring section is not used.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
struct Moby;

extern int VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(VEC3 *out, const VEC3 *pos, int *index, struct Moby **section);
extern int EnemyDropship_HoverOverFloorColSpace__FP4VEC3f(VEC3 *pos, float height);

int EnemyDropship_HoverOverFloor__FP4VEC3f(VEC3 *pos, float height)
{
    VEC3 local;
    float startY;

    VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(&local, pos, 0, 0);
    startY = local.y;
    if (EnemyDropship_HoverOverFloorColSpace__FP4VEC3f(&local, height)) {
        pos->y += local.y - startY;
        return 1;
    }
    return 0;
}
