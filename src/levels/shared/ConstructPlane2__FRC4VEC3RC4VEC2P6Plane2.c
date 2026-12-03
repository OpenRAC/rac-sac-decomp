/* Construct the line equation in the point's XZ plane. */

struct Vec3 {
    float x, y, z;
};

struct Vec2 {
    float x, y;
};

struct Plane2 {
    float x, z, distance;
};

void ConstructPlane2__FRC4VEC3RC4VEC2P6Plane2(
    const struct Vec3 *point, const struct Vec2 *normal, struct Plane2 *plane)
{
    plane->x = normal->x;
    plane->z = normal->y;
    plane->distance = -(normal->x * point->x + normal->y * point->z);
}
