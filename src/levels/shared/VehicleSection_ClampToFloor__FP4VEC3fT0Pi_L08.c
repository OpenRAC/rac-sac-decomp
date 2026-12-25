/* VehicleSection_ClampToFloor__FP4VEC3fT0Pi -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drops a position onto the floor of the section it lies in, and reports the
 * surface normal and the collision group. Returns whether a floor was found.
 * The result of the position lookup is dropped, as in the original code.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

extern int VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(VEC3 *out, const VEC3 *pos, int *group, Moby **section);
extern int VehicleSection_ClampToFloorColPos__FP4VEC3fiT0(VEC3 *pos, float height, int group, VEC3 *normal);

int VehicleSection_ClampToFloor__FP4VEC3fT0Pi(VEC3 *pos, float height, VEC3 *normal, int *outGroup)
{
    VEC3 colPos;
    int group;
    float startY;

    VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(&colPos, pos, &group, 0);
    if (outGroup != 0) {
        *outGroup = group;
    }
    startY = colPos.y;
    if (VehicleSection_ClampToFloorColPos__FP4VEC3fiT0(&colPos, height, group, normal)) {
        pos->y += colPos.y - startY;
        return 1;
    }
    return 0;
}
