/* func_L01_02B228 -- 980 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a sphere of the given radius from a start point along a direction and
 * returns the travel distance, shortened by every primitive of a list. The
 * primitives are placed by a matrix whose first axis gives the uniform scale:
 * kind 5 is an oriented box (ray against the box, then a correction when the
 * reached point is closer than the radius) and kind 0 a sphere treated in the
 * same way. Kind 4 and other kinds are skipped.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_01D4A8.c.
 */

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix {
    Vec4 row[4];
} Matrix;

typedef struct Axes {
    Vec3 x;
    Vec3 y;
    Vec3 z;
} Axes;

typedef struct BoxWork {
    Axes axes;
    float pad24[3];
    Vec4 center;
    Vec4 extent;
    Vec4 point;
    Vec4 closest;
} BoxWork;

typedef struct SphereWork {
    Vec4 center;
    Vec4 point;
} SphereWork;

typedef union Work {
    BoxWork box;
    SphereWork sphere;
} Work;

typedef struct Shape {
    int kind;
    Vec3 center;
    char pad10[4];
    Vec3 extent;
    char pad20[8];
} Shape;

extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(Vec3 *out, const Matrix *matrix, const Vec3 *v);
extern int IntersectRayWithNormalOBB__FPfPC4VEC3T1fT1N41(float *out, const Vec3 *start, const Vec3 *direction, const Vec3 *center, const Vec3 *extent, const Vec3 *x, const Vec3 *y, const Vec3 *z, float limit);
extern float NearestPointOnNormalOBBToPoint__FP4VEC3PC4VEC3N51(Vec3 *out, const Vec3 *center, const Vec3 *extent, const Vec3 *x, const Vec3 *y, const Vec3 *z, const Vec3 *point);
extern float func_L01_0294C8(const Vec3 *target, const Vec3 *direction, const Vec3 *point, float squared);
extern float func_L01_029418(const Vec3 *start, const Vec3 *direction, const Vec3 *center, float squared);
extern int IntersectRayWithSphere__FPfPC4VEC3T1fT1f(float *out, const Vec3 *start, const Vec3 *direction, const Vec3 *center, float limit, float squared);

static inline float Length(const Vec3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    return sqrtf(squared);
}

static inline float DistanceSq(const Vec3 *a, const Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static inline void Scale(Vec3 *out, float s, const Vec3 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static inline void MulAdd(Vec3 *out, const Vec3 *a, const Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static inline int SweepOrientedBox(float *out, const Vec3 *start, const Vec3 *direction, const Vec3 *center, const Vec3 *extent, const Axes *axes, float limit)
{
    return IntersectRayWithNormalOBB__FPfPC4VEC3T1fT1N41(out, start, direction, center, extent, &axes->x, &axes->y, &axes->z, limit);
}

static inline float BoxDistanceSq(Vec3 *closest, const Vec3 *center, const Vec3 *extent, const Axes *axes, const Vec3 *point)
{
    return NearestPointOnNormalOBBToPoint__FP4VEC3PC4VEC3N51(closest, center, extent, &axes->x, &axes->y, &axes->z, point);
}

float func_L01_02B228(const Vec3 *start, const Vec3 *direction, float limit, float radius, const Shape *shapes, int count, const Matrix *matrix)
{
    float scale = Length((const Vec3 *)&matrix->row[0]);
    const Shape *shape = shapes;
    const Shape *end = shape + count;
    Work work;

    for (; shape != end; shape++) {
        switch (shape->kind) {
        case 4:
            break;
        case 5: {
            float inverse = 1.0f / scale;
            float squared = radius * radius;
            float distance;

            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3((Vec3 *)&work.box.center, matrix, &shape->center);
            Scale(&work.box.axes.x, inverse, (const Vec3 *)&matrix->row[0]);
            Scale(&work.box.axes.y, inverse, (const Vec3 *)&matrix->row[1]);
            Scale(&work.box.axes.z, inverse, (const Vec3 *)&matrix->row[2]);
            Scale((Vec3 *)&work.box.extent, scale, &shape->extent);
            distance = limit;
            if ((unsigned char)SweepOrientedBox(&distance, start, direction, (Vec3 *)&work.box.center, (Vec3 *)&work.box.extent, &work.box.axes, limit))
                distance -= radius;
            MulAdd((Vec3 *)&work.box.point, start, direction, distance);
            if (BoxDistanceSq((Vec3 *)&work.box.closest, (Vec3 *)&work.box.center, (Vec3 *)&work.box.extent, &work.box.axes, (Vec3 *)&work.box.point) < squared)
                distance -= func_L01_0294C8((Vec3 *)&work.box.closest, direction, (Vec3 *)&work.box.point, squared);
            limit = distance;
            break;
        }
        case 0: {
            float size;
            float distance;
            float reach;
            float squared;

            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3((Vec3 *)&work.sphere.center, matrix, &shape->center);
            size = shape->extent.x * scale;
            distance = limit;
            if (IntersectRayWithSphere__FPfPC4VEC3T1fT1f(&distance, start, direction, (Vec3 *)&work.sphere.center, limit, size * size))
                distance -= radius;
            MulAdd((Vec3 *)&work.sphere.point, start, direction, distance);
            reach = radius + size;
            squared = reach * reach;
            if (DistanceSq((Vec3 *)&work.sphere.center, (Vec3 *)&work.sphere.point) < squared)
                distance = func_L01_029418(start, direction, (Vec3 *)&work.sphere.center, squared);
            limit = distance;
            break;
        }
        }
    }
    return limit;
}
