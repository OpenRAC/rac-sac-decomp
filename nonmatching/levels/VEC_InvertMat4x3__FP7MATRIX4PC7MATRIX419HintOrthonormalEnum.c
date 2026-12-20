/* VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum -- 228 bytes. FE.REL 0x05AA38 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x2E; 6 of 57 words differ.
 * The call, the stores and the arithmetic structure match. The only
 * differences are which float registers hold the second and third column-0
 * inputs: the attempt swaps them, so two loads, the negations and two later
 * stores use each other's registers. Float register allocation class.
 *
 * Inverts a rigid transform stored as a 4x3 matrix: it writes the
 * transposed rotation block and the negated, rotated translation. It first
 * calls an orthonormality check whose result is ignored, and it never reads
 * the hint argument.
 *
 * Reopen with the nine rotation elements loaded in a different order, or
 * with the translation loaded before the rotation stores, to change the
 * order in which the column-0 inputs are loaded and therefore which float
 * registers they receive.
 */
extern int VEC_IsMatrixOrthonormalInternal__FPC4VEC3N20(const void *a, const void *b, const void *c);

void VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(float *out, const float *in, int hint)
{
    float m00;
    float m20;
    float m01;
    float m02;
    float m10;
    float m11;
    float m12;
    float m21;
    float m22;
    float t0;
    float t1;
    float t2;

    VEC_IsMatrixOrthonormalInternal__FPC4VEC3N20(in, in + 4, in + 8);
    m00 = in[0];
    m01 = in[1];
    m02 = in[2];
    m10 = in[4];
    m11 = in[5];
    m12 = in[6];
    m20 = in[8];
    m21 = in[9];
    m22 = in[10];
    out[4] = m01;
    out[5] = m11;
    out[6] = m21;
    out[8] = m02;
    out[9] = m12;
    out[10] = m22;
    out[0] = m00;
    out[1] = m10;
    out[2] = m20;
    t0 = in[12];
    t1 = in[13];
    t2 = in[14];
    out[12] = (-m00 * t0 - m01 * t1) - m02 * t2;
    out[13] = (-m10 * t0 - m11 * t1) - m12 * t2;
    out[14] = (-m20 * t0 - m21 * t1) - m22 * t2;
}
