/* func_00110E38 -- 148 bytes.
 *
 * A function of the boot executable at 0x00110E38; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies the x, y and z values of the four rows of a 4x4 matrix by three
 * factors, in place. The second argument is not read.
 */

typedef struct {
    float m[4][4];
} Mat4;

void func_00110E38(Mat4 *m, int unused, float x, float y, float z)
{
    m->m[0][0] = m->m[0][0] * x;
    m->m[0][1] = m->m[0][1] * y;
    m->m[0][2] = m->m[0][2] * z;
    m->m[1][0] = m->m[1][0] * x;
    m->m[1][1] = m->m[1][1] * y;
    m->m[1][2] = m->m[1][2] * z;
    m->m[2][0] = m->m[2][0] * x;
    m->m[2][1] = m->m[2][1] * y;
    m->m[2][2] = m->m[2][2] * z;
    m->m[3][0] = m->m[3][0] * x;
    m->m[3][1] = m->m[3][1] * y;
    m->m[3][2] = m->m[3][2] * z;
}
