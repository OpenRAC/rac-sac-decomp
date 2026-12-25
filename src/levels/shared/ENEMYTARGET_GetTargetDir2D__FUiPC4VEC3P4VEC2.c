/* ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2 -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the unit direction in the horizontal plane from a point to a target
 * and returns the horizontal distance, or 0 when it is almost nothing.
 */

typedef struct VEC3 {
    float x;   /* 0x00 */
    float y;   /* 0x04 */
    float z;   /* 0x08 */
} VEC3;

typedef struct VEC2 {
    float x;   /* 0x00 */
    float y;   /* 0x04 */
} VEC2;

typedef struct TargetRec {
    VEC3 pos;              /* 0x00 */
    char pad_0C[0x8];
    float aimOffsetY;      /* 0x14 */
    char pad_18[0x4C];
} TargetRec;               /* 0x64 */

extern TargetRec D_L01_0031AB8C[];

extern float sqrtf(float x);

/* Brings a direction to the given length and returns the length
 * it had, or 0 when it is too short to be scaled. */
static __inline__ float SetLength(VEC2 *v, float newLength)
{
    float scale = v->x * v->x + v->y * v->y;
    float length;

    if (scale < 9.53674316e-07f) {
        return 0.0f;
    }
    length = sqrtf(scale);
    scale = newLength / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    return length;
}

float ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(unsigned int index, const VEC3 *point, VEC2 *dir)
{
    const VEC3 *target = &D_L01_0031AB8C[index].pos;

    dir->x = target->x - point->x;
    dir->y = target->z - point->z;
    return SetLength(dir, 1.0f);
}
