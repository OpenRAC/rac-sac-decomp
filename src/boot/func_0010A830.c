/* func_0010A830 -- 192 bytes.
 *
 * A function of the boot executable at 0x0010A830; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Fills the three upper rows of a 4 by 4 matrix with the rotation given by a yaw
 * and a pitch angle, and clears their fourth column.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/VEC_MakeMat3x4FromYawPitch__FP7MATRIX4ff.c.
 */

extern float func_0017AAA0(float angle);
extern float func_0017A9B8(float angle);

void func_0010A830(float *matrix, float yaw, float pitch)
{
    float sin_yaw = func_0017AAA0(yaw);
    float cos_yaw = func_0017A9B8(yaw);
    float sin_pitch = func_0017AAA0(pitch);
    float cos_pitch = func_0017A9B8(pitch);
    float *row1 = matrix + 4;
    float *row2 = matrix + 8;

    matrix[0] = cos_yaw;
    matrix[1] = 0.0f;
    matrix[2] = -sin_yaw;
    matrix[3] = 0.0f;
    row1[0] = sin_pitch * sin_yaw;
    row1[1] = cos_pitch;
    row1[2] = sin_pitch * cos_yaw;
    row1[3] = 0.0f;
    row2[0] = cos_pitch * sin_yaw;
    row2[1] = -sin_pitch;
    row2[2] = cos_pitch * cos_yaw;
    row2[3] = 0.0f;
}
