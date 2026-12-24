/* func_00110A40 -- 172 bytes.
 *
 * A function of the boot executable at 0x00110A40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies a matrix with rows of four floats into a packed one of twelve floats,
 * without the fourth column, and moves its translation by an offset given in
 * the axes of the matrix. All inputs are read before the first write, so input
 * and output may be the same matrix. The second argument is not read.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_128C00.c.
 */

void func_00110A40(float *destination, void *unused, const float *source,
                 float x, float y, float z)
{
    float v0 = source[0];
    float v1 = source[1];
    float v2 = source[2];
    float v3 = source[4];
    float v4 = source[5];
    float v5 = source[6];
    float v6 = source[8];
    float v7 = source[9];
    float v8 = source[10];
    float v9 = source[12];
    float v10 = source[13];
    float v11 = source[14];
    float t9 = x * v0 + y * v3 + z * v6 + v9;
    float t10 = x * v1 + y * v4 + z * v7 + v10;
    float t11 = x * v2 + y * v5 + z * v8 + v11;
    destination[0] = v0;
    destination[1] = v1;
    destination[2] = v2;
    destination[3] = v3;
    destination[4] = v4;
    destination[5] = v5;
    destination[6] = v6;
    destination[7] = v7;
    destination[8] = v8;
    destination[9] = t9;
    destination[10] = t10;
    destination[11] = t11;
}
