/* func_L01_02AF60 -- 712 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a travel distance, a radius, a start position, a direction, a shape
 * and the shape's matrix. The retail code also computes the step to the end
 * point for every triangle, a value that is never read.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_01D1E0.c.
 */

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Mat44 {
    Vec4 row[4];
} Mat44;

typedef struct Part {
    char pad_00[0x4C];
} Part;

typedef struct Shape {
    int w00;
    int count;
    void *data;
    Part *parts;
    char pad_10[0x28];
    Vec3 lo;
    Vec3 hi;
} Shape;

extern float sqrtf(float x);
extern int func_L01_02A760(float *a0, float *a1, float *m, float *base, float *dir, float p1, float p2, float p4);
extern float MOBYCOLL_CompressWandByTriangle__FPC4VEC3T0ffPC15ColFileTriangleT0(float *p, float *d, float len, float r, void *a, void *b);

static __inline__ float Len(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Sub(Vec3 *o, Vec3 *a, Vec3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ void ToLocal(Vec3 *o, Mat44 *m, Vec3 *v, float k)
{
    o->x = Dot(v, (Vec3 *)&m->row[0]) * k;
    o->y = Dot(v, (Vec3 *)&m->row[1]) * k;
    o->z = Dot(v, (Vec3 *)&m->row[2]) * k;
}

static __inline__ void MulAdd(Vec3 *o, Vec3 *a, Vec3 *b, float k)
{
    o->x = a->x + b->x * k;
    o->y = a->y + b->y * k;
    o->z = a->z + b->z * k;
}

float func_L01_02AF60(float t, float radius, Vec3 *pos, Vec3 *dir, Shape *shape, Mat44 *m)
{
    float scale = Len((Vec3 *)&m->row[0]);
    float inv = 1.0f / scale;
    float inv2 = inv * inv;
    float r = radius * inv;
    Vec3 local_dir;
    Vec3 diff;
    Vec3 local_pos;
    Part *p;
    Part *end;
    void *data;
    float u;

    if (func_L01_02A760(&shape->lo.x, &shape->hi.x, (float *)m, &pos->x, &dir->x, inv2, t, r) == 0) {
        return t;
    }
    ToLocal(&local_dir, m, dir, inv);
    Sub(&diff, pos, (Vec3 *)&m->row[3]);
    ToLocal(&local_pos, m, &diff, inv2);
    u = t * inv;
    data = shape->data;
    p = shape->parts;
    end = p + shape->count;
    for (; p != end; p++) {
        Vec3 point;
        Vec3 step;

        MulAdd(&point, &local_pos, &local_dir, u);
        Sub(&step, &point, &local_pos);
        u = MOBYCOLL_CompressWandByTriangle__FPC4VEC3T0ffPC15ColFileTriangleT0(&local_pos.x, &local_dir.x, u, r, p, data);
    }
    return u * scale;
}
