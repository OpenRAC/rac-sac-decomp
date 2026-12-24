/* func_00111348 -- 112 bytes.
 *
 * A function of the boot executable at 0x00111348; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies each of the three rows of a 3x3 matrix by its own factor, in
 * place. The function at 0x00111268 has the same code. The first argument is
 * not read.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_128FD8.c.
 */

typedef struct {
    float e[9];
} Rec;

void func_00111348(int unused, Rec *v, float m0, float m1, float m2)
{
    v->e[0] = m0 * v->e[0];
    v->e[1] = m0 * v->e[1];
    v->e[2] = m0 * v->e[2];
    v->e[3] = m1 * v->e[3];
    v->e[4] = m1 * v->e[4];
    v->e[5] = m1 * v->e[5];
    v->e[6] = m2 * v->e[6];
    v->e[7] = m2 * v->e[7];
    v->e[8] = m2 * v->e[8];
}
