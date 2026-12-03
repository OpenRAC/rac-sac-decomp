/* Differentiate each axis of the three-dimensional cubic. */

struct Vec4 {
    float values[4];
};

struct Cubic3D {
    struct Vec4 x, y, z;
};

extern void MU_DifferentiateCubic__FP4VEC4PC4VEC4(struct Vec4 *output, const struct Vec4 *input);

void MU_DifferentiateCubic__FP7Cubic3DPC7Cubic3D(
    struct Cubic3D *output, const struct Cubic3D *input)
{
    MU_DifferentiateCubic__FP4VEC4PC4VEC4(&output->x, &input->x);
    MU_DifferentiateCubic__FP4VEC4PC4VEC4(&output->y, &input->y);
    MU_DifferentiateCubic__FP4VEC4PC4VEC4(&output->z, &input->z);
}
