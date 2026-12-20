/* ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3 -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the squared 3D distance between a point and the position of
 * target record [index] (records of 100 bytes).
 *
 * Adapted from rac-sac-decomp src/levels/shared/ENEMYTARGET_GetTargetDist2DSq__FUiPC4VEC3.c.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct TargetRec {
    VEC3 pos;            /* 0x00 */
    char pad_0C[0x58];
} TargetRec;

extern TargetRec D_L01_0031AB8C[];

float ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(unsigned int index, const VEC3 *point)
{
    const VEC3 *target = &D_L01_0031AB8C[index].pos;
    float dx = point->x - target->x;
    float dy = point->y - target->y;
    float dz = point->z - target->z;

    return dx * dx + dy * dy + dz * dz;
}
