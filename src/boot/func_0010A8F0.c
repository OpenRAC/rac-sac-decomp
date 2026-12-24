/* func_0010A8F0 -- 180 bytes.
 *
 * A function of the boot executable at 0x0010A8F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Fills a 3 by 3 rotation matrix from a yaw and a pitch angle.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/VEC_MakeMat3FromYawPitch__FP7MATRIX3ff.c.
 */

extern float func_0017AAA0(float);
extern float func_0017A9B8(float);

void func_0010A8F0(float *matrix, float first, float second)
{
    float sin_first = func_0017AAA0(first);
    float cos_first = func_0017A9B8(first);
    float sin_second = func_0017AAA0(second);
    float cos_second = func_0017A9B8(second);
    float *r1 = matrix + 3;
    float *r2 = matrix + 6;

    matrix[0] = cos_first;
    matrix[1] = 0.0f;
    matrix[2] = -sin_first;
    r1[0] = sin_second * sin_first;
    r1[1] = cos_second;
    r1[2] = sin_second * cos_first;
    r2[0] = cos_second * sin_first;
    r2[1] = -sin_second;
    r2[2] = cos_second * cos_first;
}
