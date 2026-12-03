struct Vec3 {
    float x, y, z;
};

float NearestPointOnLineAndSegmentLocal__FPfT0PC4VEC3T2(
    float *height, float *fraction, const struct Vec3 *start, const struct Vec3 *end)
{
    float x0 = start->x;
    float y0 = start->y;
    float x1 = end->x;
    float y1 = end->y;
    float dx = x1 - x0;
    float dy = y1 - y0;
    float z0 = start->z;
    float projection = -(dx * x0 + dy * y0);
    float z1 = end->z;
    float length_squared;
    float t;
    float x, y;

    if (projection < 0.00000095367431640625f) {
        *height = z0;
        *fraction = 0.0f;
        return x0 * x0 + y0 * y0;
    }

    length_squared = dx * dx + dy * dy;
    if (length_squared < projection) {
        *height = z1;
        *fraction = 1.0f;
        return x1 * x1 + y1 * y1;
    }

    t = projection / length_squared;
    x = x0 + dx * t;
    y = y0 + dy * t;
    *height = z0 + (z1 - z0) * t;
    *fraction = t;
    return x * x + y * y;
}
