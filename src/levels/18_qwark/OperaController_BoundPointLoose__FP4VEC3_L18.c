struct Vec3;
extern void OperaController_BoundPointX__FP4VEC3(struct Vec3 *point);

struct Vec3 {
    float x, y, z;
};

void OperaController_BoundPointLoose__FP4VEC3(struct Vec3 *point)
{
    if (point->z > 27.0f) {
        point->z = 27.0f;
    }
    OperaController_BoundPointX__FP4VEC3(point);
}
