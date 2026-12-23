/* VehicleObstacle_ReactToObstacles__FP4VEC3PPC4MobyPC4VEC3UiT0 -- 520 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes a position out of the obstacles around it, first in its own section
 * and then in the next one, and reports the position tested in section space.
 */

typedef struct Moby Moby;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

extern int VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(VEC3 *out, const VEC3 *pos, int *section, Moby **sectionMoby);
extern int VehicleObstacle_ReactToObstaclesCollisionPos__FP4VEC3PPC4MobyPC4VEC3Uii(VEC3 *pos, const Moby **hit, const VEC3 *velocity, unsigned int flags, int section);
extern int VehicleSection_GetCollPosNextSection__FP4MobyP4VEC3PC4VEC3Pi(Moby *sectionMoby, VEC3 *out, const VEC3 *pos, int *section);

/* Applies to pos the movement from before to after. */
static __inline__ void ApplyPush(VEC3 *pos, const VEC3 *after, const VEC3 *before)
{
    VEC3 push;

    push.x = after->x - before->x;
    push.y = after->y - before->y;
    push.z = after->z - before->z;
    pos->x += push.x;
    pos->y += push.y;
    pos->z += push.z;
}

static __inline__ void CopyVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

int VehicleObstacle_ReactToObstacles__FP4VEC3PPC4MobyPC4VEC3UiT0(VEC3 *pos, const Moby **hit, const VEC3 *velocity, unsigned int flags, VEC3 *outPos)
{
    VEC3 current;
    VEC3 before;
    int section;
    Moby *sectionMoby = 0;
    int result;

    VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(&current, pos, &section, &sectionMoby);
    before = current;
    result = VehicleObstacle_ReactToObstaclesCollisionPos__FP4VEC3PPC4MobyPC4VEC3Uii(&current, hit, velocity, flags, section);
    if (result == 2 || result == 4) {
        ApplyPush(pos, &current, &before);
    }
    if (result != 0) {
        if (outPos != 0) {
            CopyVec3(outPos, &current);
        }
    } else {
        VEC3 next;

        if (VehicleSection_GetCollPosNextSection__FP4MobyP4VEC3PC4VEC3Pi(sectionMoby, &next, &current, &section)) {
            VEC3 nextBefore = next;
            int nextResult;

            nextResult = VehicleObstacle_ReactToObstaclesCollisionPos__FP4VEC3PPC4MobyPC4VEC3Uii(&next, hit, velocity, flags, section);
            if (nextResult == 2 || nextResult == 4) {
                ApplyPush(pos, &next, &nextBefore);
            }
        }
        if (outPos != 0) {
            CopyVec3(outPos, &next);
        }
    }
    return result;
}
