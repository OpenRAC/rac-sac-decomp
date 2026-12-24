/* func_00110FD8 -- 112 bytes.
 *
 * A function of the boot executable at 0x00110FD8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Scales the three rows of the upper 3x3 of a 4-column matrix by three factors
 * and writes them to a packed 3x3 matrix. The second parameter is not used.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_129048.c.
 */
typedef struct {
    float m[3][3];
} Mat3;

typedef struct {
    float m[3][4];
} Mat34;

void func_00110FD8(Mat3 *out, int unused, Mat34 *in, float s0, float s1, float s2)
{
    float r00, r01, r02, r10, r11, r12, r20, r21, r22;

    r00 = s0 * in->m[0][0];
    r01 = s0 * in->m[0][1];
    r02 = s0 * in->m[0][2];
    r10 = s1 * in->m[1][0];
    r11 = s1 * in->m[1][1];
    r12 = s1 * in->m[1][2];
    r20 = s2 * in->m[2][0];
    r21 = s2 * in->m[2][1];
    r22 = s2 * in->m[2][2];
    out->m[0][0] = r00;
    out->m[0][1] = r01;
    out->m[0][2] = r02;
    out->m[1][0] = r10;
    out->m[1][1] = r11;
    out->m[1][2] = r12;
    out->m[2][0] = r20;
    out->m[2][1] = r21;
    out->m[2][2] = r22;
}
