/* func_00102B90 -- 256 bytes.
 *
 * A function of the boot executable at 0x00102B90; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Builds a 4x4 perspective matrix from the near and far distances and a scale
 * for x and y. With the flag set only the last element of the third row is one
 * and everything else is zero; the retail code stores these zeros from a float
 * value. The first argument is not used.
 */

typedef struct Vector
{
    float x;
    float y;
    float z;
    float w;
} Vector;

typedef struct Matrix
{
    Vector row[4];
} Matrix;

static __inline__ void SetVector(Vector *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

void func_00102B90(void *self, Matrix *matrix, int flat,
                   float near_z, float far_z, float scale)
{
    if (flat) {
        float zero = 0.0f;

        SetVector(&matrix->row[0], zero, zero, zero, zero);
        SetVector(&matrix->row[1], zero, zero, zero, zero);
        SetVector(&matrix->row[2], zero, zero, zero, 1.0f);
        SetVector(&matrix->row[3], zero, zero, zero, zero);
    } else {
        float n = -near_z;
        float f = -far_z;

        SetVector(&matrix->row[0], scale * 0.0009770395701f, 0.0f, 0.0f, 0.0f);
        SetVector(&matrix->row[1], 0.0f, scale * 0.0009770395701f, 0.0f, 0.0f);
        SetVector(&matrix->row[2], 0.0f, 0.0f, (f + n) / (f - n), 1.0f);
        SetVector(&matrix->row[3], 0.0f, 0.0f, f * n * -2.0f / (f - n), 0.0f);
    }
}
