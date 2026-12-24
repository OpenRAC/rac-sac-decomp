/* MU_CalcHermiteCubic__FP7Cubic3DPC4VEC3N31 -- 408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the cubic polynomial of each axis for a Hermite curve given by its
 * end points and end tangents. As in the original, each temporary vector is
 * cleared before all four of its members are set.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Cubic3D {
    VEC4 axis[3];
} Cubic3D;

extern const MATRIX4 D_FE_001250E8;
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const MATRIX4 *m, const VEC4 *v);

void MU_CalcHermiteCubic__FP7Cubic3DPC4VEC3N31(
    Cubic3D *out, const VEC3 *p0, const VEC3 *v0, const VEC3 *p1, const VEC3 *v1)
{
    VEC4 x = (VEC4){ p0->x, p1->x, v0->x, v1->x };
    VEC4 y = (VEC4){ p0->y, p1->y, v0->y, v1->y };
    VEC4 z = (VEC4){ p0->z, p1->z, v0->z, v1->z };

    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&out->axis[0], &D_FE_001250E8, &x);
    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&out->axis[1], &D_FE_001250E8, &y);
    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&out->axis[2], &D_FE_001250E8, &z);
}
