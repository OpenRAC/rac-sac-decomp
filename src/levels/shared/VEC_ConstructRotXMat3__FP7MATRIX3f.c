/* VEC_ConstructRotXMat3__FP7MATRIX3f -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a rotation about the X axis as a 3x3 matrix.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/VEC_ConstructRotZMat3__FP7MATRIX3f_LEVEL_01.c.
 */
typedef struct {
    float m[9];
} MATRIX3;

extern float sinf(float x);
extern float cosf(float x);

void VEC_ConstructRotXMat3__FP7MATRIX3f(MATRIX3 *out, float angle) {
    float s = sinf(angle);
    float c = cosf(angle);

    out->m[0] = 1.0f;
    out->m[1] = 0.0f;
    out->m[2] = 0.0f;
    out->m[3] = 0.0f;
    out->m[4] = c;
    out->m[5] = s;
    out->m[6] = 0.0f;
    out->m[7] = -s;
    out->m[8] = c;
}
