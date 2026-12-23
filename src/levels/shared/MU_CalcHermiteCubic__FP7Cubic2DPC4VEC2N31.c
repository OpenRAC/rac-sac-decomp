/* MU_CalcHermiteCubic__FP7Cubic2DPC4VEC2N31 -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the polynomial coefficients of a two-dimensional Hermite curve from
 * its end points and tangents.
 */

typedef struct { float x, y; } VEC2;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

typedef struct Cubic2D {
    VEC4 axis[2];
} Cubic2D;

extern const MATRIX4 D_FE_001250E8;
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const MATRIX4 *m, const VEC4 *v);

void MU_CalcHermiteCubic__FP7Cubic2DPC4VEC2N31(Cubic2D *out, const VEC2 *start, const VEC2 *startTangent, const VEC2 *end, const VEC2 *endTangent)
{
    VEC4 x = (VEC4){ start->x, end->x, startTangent->x, endTangent->x };

    {
        VEC4 y = (VEC4){ start->y, end->y, startTangent->y, endTangent->y };

        VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&out->axis[0], &D_FE_001250E8, &x);
        VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&out->axis[1], &D_FE_001250E8, &y);
    }
}
