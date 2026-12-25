/* func_0010AAA0 -- 100 bytes.
 *
 * A function of the boot executable at 0x0010AAA0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Fills a 4 by 4 matrix with the identity rotation and the given position.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

void func_0010AAA0(float *matrix, VEC3 *position)
{
    float x = position->x;
    float y = position->y;
    float z = position->z;
    float *row1 = matrix + 4;
    float *row2 = matrix + 8;
    float *row3 = matrix + 12;

    matrix[0] = 1.0f;
    matrix[1] = 0.0f;
    matrix[2] = 0.0f;
    matrix[3] = 0.0f;
    row1[0] = 0.0f;
    row1[1] = 1.0f;
    row1[2] = 0.0f;
    row1[3] = 0.0f;
    row2[0] = 0.0f;
    row2[1] = 0.0f;
    row2[2] = 1.0f;
    row2[3] = 0.0f;
    row3[0] = x;
    row3[1] = y;
    row3[2] = z;
    row3[3] = 1.0f;
}
