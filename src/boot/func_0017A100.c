/* func_0017A100 -- 400 bytes.
 *
 * A function of the boot executable at 0x0017A100; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Builds the matrix that projects a shadow on the plane a, b, c. A mode other than
 * 0 takes the light as a point, mode 0 as a direction.
 */

void func_0017A100(float (*out)[4], float *light, float a, float b, float c, int mode)
{
    if (mode != 0) {
        float x = light[0];
        float y = light[1];
        float z = light[2];
        float d = 1.0f - (a * x + b * y + c * z);

        out[0][0] = a * x + d;
        out[1][0] = b * x;
        out[2][0] = c * x;
        out[3][0] = -x;
        out[0][1] = a * y;
        out[1][1] = b * y + d;
        out[2][1] = c * y;
        out[3][1] = -y;
        out[0][2] = a * z;
        out[1][2] = b * z;
        out[2][2] = c * z + d;
        out[3][2] = -z;
        out[0][3] = a;
        out[1][3] = b;
        out[2][3] = c;
        out[3][3] = d - 1.0f;
    } else {
        float x = light[0];
        float y = light[1];
        float z = light[2];
        float d = a * x + b * y + c * z;
        float n = -1.0f / d;

        out[0][0] = n * (a * x - d);
        out[1][0] = n * (b * x);
        out[2][0] = n * (c * x);
        out[3][0] = n * -x;
        out[0][1] = n * (a * y);
        out[1][1] = n * (b * y - d);
        out[2][1] = n * (c * y);
        out[3][1] = n * -y;
        out[0][2] = n * (a * z);
        out[1][2] = n * (b * z);
        out[2][2] = n * (c * z - d);
        out[3][2] = n * -z;
        out[0][3] = 0.0f;
        out[1][3] = 0.0f;
        out[2][3] = 0.0f;
        out[3][3] = n * -d;
    }
}
