struct Vec2 {
    float x, y;
};

struct Vec4 {
    float x, y, z, w;
};

int GU_IsPointToLeft__H2Z4VEC2Z4VEC4_PCX01PCX11_b(const struct Vec2 *direction, const struct Vec4 *point)
{
    int left = 1;
    float area = direction->y * point->x - direction->x * point->z;

    if (!(area > 0.0f))
        left = 0;
    return left;
}
