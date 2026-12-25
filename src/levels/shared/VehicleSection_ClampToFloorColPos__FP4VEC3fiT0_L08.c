/* VehicleSection_ClampToFloorColPos__FP4VEC3fiT0 -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drops a position onto the floor of one collision group when the floor is less
 * than the given height away, and reports the normal of the surface. Returns
 * whether a floor was found.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct CollSurfaceInfo {
    VEC3 normal; /* 0x00 */
    int unk_0C;
    void *moby;  /* 0x10 */
    int type;    /* 0x14 */
    int unk_18[2];
} CollSurfaceInfo; /* 0x20 */

typedef struct FloorRange {
    float below; /* 0x00 */
} FloorRange;

extern FloorRange D_L08_0024E844;

extern int MOBYCOLL_CollideDownRayWithWorldGroupMask__FPfP15CollSurfaceInfoPC4VEC3fiiUi(float *distance,
    CollSurfaceInfo *info, const VEC3 *from, float toHeight, int flags, int unk5, unsigned int groupMask);

int VehicleSection_ClampToFloorColPos__FP4VEC3fiT0(VEC3 *pos, float height, int group, VEC3 *normal)
{
    CollSurfaceInfo info;
    float distance;
    unsigned char hit;

    pos->y += height;
    hit = MOBYCOLL_CollideDownRayWithWorldGroupMask__FPfP15CollSurfaceInfoPC4VEC3fiiUi(&distance, &info, pos,
            pos->y - D_L08_0024E844.below, 0x78, 0, 1 << group);
    if (hit) {
        if (distance < height + height) {
            pos->y -= distance;
            if (normal != 0) {
                normal->x = info.normal.x;
                normal->y = info.normal.y;
                normal->z = info.normal.z;
            }
            return 1;
        }
    }
    return 0;
}
