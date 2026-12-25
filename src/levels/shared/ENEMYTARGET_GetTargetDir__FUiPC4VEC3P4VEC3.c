/* ENEMYTARGET_GetTargetDir__FUiPC4VEC3P4VEC3 -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the unit direction from a point to a target and returns the
 * distance, or 0 when the two are almost at the same place.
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

/* Scales a direction to unit length; returns its previous length, or 0 when
 * the direction is too short to be scaled. */
static __inline__ float Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSq < 9.53674316e-07f) {
        return 0.0f;
    }
    length = sqrtf(lengthSq);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

float ENEMYTARGET_GetTargetDir__FUiPC4VEC3P4VEC3(unsigned int index, const VEC3 *point, VEC3 *dir)
{
    const VEC3 *target = &D_L01_0031AB8C[index].pos;

    dir->x = target->x - point->x;
    dir->y = target->y - point->y;
    dir->z = target->z - point->z;

    return Normalize(dir);
}
