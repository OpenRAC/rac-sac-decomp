/* MatrixMul__FP7MATRIX317MatrixOpScaleEnumPC7MATRIX4fff -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scales the rotation part of a 4x4 matrix by three factors, one per row, and
 * stores the result in the packed 3x3 matrix.
 */

typedef struct {
    float v[9];
} M3;

typedef struct {
    float v[16];
} M4;

void MatrixMul__FP7MATRIX317MatrixOpScaleEnumPC7MATRIX4fff(M3 *a0, int scaleEnum, const M4 *a2, float s, float t, float u)
{
    float x0 = a2->v[0];
    float x1 = a2->v[1];
    float x2 = a2->v[2];
    float x3 = a2->v[4];
    float x4 = a2->v[5];
    float x5 = a2->v[6];
    float x6 = a2->v[8];
    float x7 = a2->v[9];
    float x8 = a2->v[10];

    a0->v[0] = s * x0;
    a0->v[1] = s * x1;
    a0->v[2] = s * x2;
    a0->v[3] = t * x3;
    a0->v[4] = t * x4;
    a0->v[5] = t * x5;
    a0->v[6] = u * x6;
    a0->v[7] = u * x7;
    a0->v[8] = u * x8;
}
