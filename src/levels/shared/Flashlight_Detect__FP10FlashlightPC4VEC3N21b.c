/* Flashlight_Detect__FP10FlashlightPC4VEC3N21b -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether one of two points of a target lies inside the beam of a
 * flashlight and can be seen from the given eye position.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    float m[3][4];
} MATRIX43;

typedef struct Flashlight {
    char pad_00[0x40];
    MATRIX43 inverse;                   /* 0x40 */
} Flashlight;

extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern int func_L01_115670(const VEC3 *eye, const VEC3 *point, int flag);

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

int Flashlight_Detect__FP10FlashlightPC4VEC3N21b(const Flashlight *self, const VEC3 *eye, const VEC3 *feet, const VEC3 *head, int flag)
{
    VEC3 localHead;
    VEC3 localFeet;

    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&localHead, &self->inverse, head);
    if (LengthSquared(&localHead) <= 1.0f && func_L01_115670(eye, head, flag))
        return 1;
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&localFeet, &self->inverse, feet);
    if (LengthSquared(&localFeet) <= 1.0f && func_L01_115670(eye, feet, flag))
        return 1;
    return 0;
}
