struct Vec4 {
    float x, y, z, w;
};

float func_00105798(const struct Vec4 *a, const struct Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w;
}
