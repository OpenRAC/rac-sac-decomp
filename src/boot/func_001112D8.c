/* func_001112D8 -- 112 bytes.
 *
 * A function of the boot executable at 0x001112D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies the x, y and z values of each of the three rows of a matrix with
 * rows of four floats by the factor of the row, in place. The fourth values
 * are not changed. The first argument is not read.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_129048.c.
 */

typedef struct {
    float f_00;
    float f_04;
    float f_08;
    float f_0C;
    float f_10;
    float f_14;
    float f_18;
    float f_1C;
    float f_20;
    float f_24;
    float f_28;
} Mat;

void func_001112D8(int unused, Mat *a1, float v0, float v1, float v2)
{
    a1->f_00 = v0 * a1->f_00;
    a1->f_04 = v0 * a1->f_04;
    a1->f_08 = v0 * a1->f_08;
    a1->f_10 = v1 * a1->f_10;
    a1->f_14 = v1 * a1->f_14;
    a1->f_18 = v1 * a1->f_18;
    a1->f_20 = v2 * a1->f_20;
    a1->f_24 = v2 * a1->f_24;
    a1->f_28 = v2 * a1->f_28;
}
