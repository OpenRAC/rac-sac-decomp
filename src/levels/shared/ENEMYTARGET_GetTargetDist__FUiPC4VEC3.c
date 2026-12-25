/* ENEMYTARGET_GetTargetDist__FUiPC4VEC3 -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the distance between a point and the position of a target.
 */

typedef struct VEC3 {
    float x;   /* 0x00 */
    float y;   /* 0x04 */
    float z;   /* 0x08 */
} VEC3;

typedef struct TargetRec {
    VEC3 pos;              /* 0x00 */
    char pad_0C[0x8];
    float aimOffsetY;      /* 0x14 */
    char pad_18[0x4C];
} TargetRec;               /* 0x64 */

extern TargetRec D_L01_0031AB8C[];

extern float sqrtf(float x);

float ENEMYTARGET_GetTargetDist__FUiPC4VEC3(unsigned int index, const VEC3 *point)
{
    const VEC3 *target = &D_L01_0031AB8C[index].pos;
    float dx = point->x - target->x;
    float dy = point->y - target->y;
    float dz = point->z - target->z;

    return sqrtf(dx * dx + dy * dy + dz * dz);
}
