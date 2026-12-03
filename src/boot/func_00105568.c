struct Vec4 {
    float x, y, z, w;
};

void func_00105568(struct Vec4 *output, const struct Vec4 *input)
{
    output->x = -input->x;
    output->y = -input->y;
    output->z = -input->z;
    output->w = input->w;
}
