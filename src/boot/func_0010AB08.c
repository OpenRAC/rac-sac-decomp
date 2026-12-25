/* func_0010AB08 -- 88 bytes.
 *
 * A function of the boot executable at 0x0010AB08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts a direction vector to a yaw angle (arc tangent of x and z) and a
 * pitch angle (negated arc sine of y).
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_1265C8.c.
 */

extern float func_0017AE18(float y, float x);
extern float func_0017AD18(float x);

void func_0010AB08(float *yaw, float *pitch, float *v)
{
    float x, y, z;

    x = v[0];
    y = v[1];
    z = v[2];
    *yaw = func_0017AE18(x, z);
    *pitch = -func_0017AD18(y);
}
