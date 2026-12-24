/* func_L01_016250 -- 1252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a moving capsule against the triangles of a mesh: the whole mesh is
 * rejected by its bounds, then each triangle by its bounds in the frame of the
 * capsule, and the rest go to the narrow test. In debug mode the triangles are
 * drawn, rejected ones in another colour.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_00CCA0.c.
 */

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Matrix44 {
    float m[4][4];
} Matrix44;

typedef struct Matrix43 {
    float m[4][3];
} Matrix43;

typedef struct Capsule {
    char pad_00[0x30];
    Vec3 axis_30;
    float pad_3C;
    float radius_40;
    char pad_44[8];
    float length_4C;
} Capsule;

typedef struct Triangle {
    unsigned short vertices_00[3];
    char pad_06[0x48 - 0x06];
    unsigned short flags_48;
    char pad_4A[2];
} Triangle;

typedef struct Mesh {
    char pad_00[4];
    int triangle_count_04;
    Vec3 *vertices_08;
    Triangle *triangles_0C;
    char pad_10[0x38 - 0x10];
    Vec3 low_38;
    Vec3 high_44;
} Mesh;

typedef struct Work {
    Vec3 points[3];
    Vec3 aligned[3];
} Work;

typedef struct Contact {
    char pad_00[0xC];
    Vec3 start_0C;
    Vec3 offset_18;
} Contact;

typedef struct EngineConfig {
    unsigned char field_00;
    unsigned char draw_collision_01;
} EngineConfig;

extern EngineConfig g_EC;

extern float sqrtf(float x);
extern float fabsf(float x);
extern int TestOBBWithRayInternal__FPC4VEC3N70fff(Vec3 *low, Vec3 *high, float *axis0, float *axis1, float *axis2, float *origin, Vec3 *start, Vec3 *direction, float length, float scale, float margin);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(Vec3 *out, Matrix43 *matrix, Vec3 *point);
extern void VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(Vec3 *out, Capsule *matrix, Vec3 *point, int flag);
extern void func_L01_043D98(Capsule *capsule, Contact *contact, Vec3 *points);

extern void DEBUGDRAW_DrawTriangle__FPC4VEC3N20UiPC7MATRIX4(const Vec3 *a, const Vec3 *b, const Vec3 *c, unsigned int color, const Matrix44 *matrix);

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float Min(float a, float b)
{
    float difference = fabsf(b - a);

    return (a + b - difference) * 0.5f;
}

static __inline__ float Max(float a, float b)
{
    float difference = fabsf(b - a);

    return (a + b + difference) * 0.5f;
}

static __inline__ void Translate(Matrix43 *d, const Matrix44 *s, float x, float y, float z)
{
    d->m[0][0] = s->m[0][0];
    d->m[0][1] = s->m[0][1];
    d->m[0][2] = s->m[0][2];
    d->m[1][0] = s->m[1][0];
    d->m[1][1] = s->m[1][1];
    d->m[1][2] = s->m[1][2];
    d->m[2][0] = s->m[2][0];
    d->m[2][1] = s->m[2][1];
    d->m[2][2] = s->m[2][2];
    d->m[3][0] = s->m[3][0] + x;
    d->m[3][1] = s->m[3][1] + y;
    d->m[3][2] = s->m[3][2] + z;
}

static __inline__ int MissesBox(const Vec3 *p, float radius, float length)
{
    float low = -radius;
    float x0 = p[0].x;
    float y0 = p[0].y;
    float z0 = p[0].z;
    float x1 = p[1].x;
    float y1 = p[1].y;
    float z1 = p[1].z;
    float x2 = p[2].x;
    float y2 = p[2].y;
    float z2 = p[2].z;
    float low_x = Min(x0, Min(x1, x2));
    float low_y = Min(y0, Min(y1, y2));
    float low_z = Min(z0, Min(z1, z2));
    float high_x = Max(x0, Max(x1, x2));
    float high_y = Max(y0, Max(y1, y2));
    float high_z = Max(z0, Max(z1, z2));

    return low_x > radius || high_x < low || low_y > radius || high_y < low || low_z > length + radius || high_z < low;
}

static __inline__ int BoxNearSegment(Vec3 *box_low, Vec3 *box_high, Matrix44 *matrix, Vec3 *start, Vec3 *direction, float length, float radius)
{
    float square = matrix->m[0][0] * matrix->m[0][0] + matrix->m[0][1] * matrix->m[0][1] + matrix->m[0][2] * matrix->m[0][2];
    float margin = radius * sqrtf(square);

    return (unsigned char)TestOBBWithRayInternal__FPC4VEC3N70fff(box_low, box_high, matrix->m[0], matrix->m[1], matrix->m[2], matrix->m[3], start, direction, length, square, margin);
}

static __inline__ void TestTriangle(Capsule *capsule, Contact *contact, Vec3 *points)
{
    func_L01_043D98(capsule, contact, points);
}

void func_L01_016250(Capsule *capsule, Contact *contact, Mesh *mesh, Matrix44 *matrix)
{
    Matrix43 local;
    Work work;
    Triangle *triangle;
    Triangle *end;
    Vec3 *vertices;

    if (!BoxNearSegment(&mesh->low_38, &mesh->high_44, matrix, &contact->start_0C, &capsule->axis_30, capsule->length_4C, capsule->radius_40))
        return;
    Translate(&local, matrix, -contact->offset_18.x, -contact->offset_18.y, -contact->offset_18.z);
    triangle = mesh->triangles_0C;
    end = triangle + mesh->triangle_count_04;
    vertices = mesh->vertices_08;
    for (; triangle != end; triangle++) {
        if (triangle->flags_48 & 0x10)
            continue;
        VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&work.points[0], &local, &vertices[triangle->vertices_00[0]]);
        VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&work.points[1], &local, &vertices[triangle->vertices_00[1]]);
        VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&work.points[2], &local, &vertices[triangle->vertices_00[2]]);
        VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(&work.aligned[0], capsule, &work.points[0], 0);
        VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(&work.aligned[1], capsule, &work.points[1], 0);
        VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(&work.aligned[2], capsule, &work.points[2], 0);
        if ((unsigned char)MissesBox(work.aligned, capsule->radius_40, capsule->length_4C)) {
            if (g_EC.draw_collision_01) {
                Vec3 world[3];
                int i;

                for (i = 0; i < 3; i++)
                    Add(&world[i], &work.points[i], &contact->offset_18);
                DEBUGDRAW_DrawTriangle__FPC4VEC3N20UiPC7MATRIX4(&world[0], &world[1], &world[2], 0xFF0000FF, 0);
            }
        } else {
            if (g_EC.draw_collision_01) {
                Vec3 world[3];
                int i;

                for (i = 0; i < 3; i++)
                    Add(&world[i], &work.points[i], &contact->offset_18);
                DEBUGDRAW_DrawTriangle__FPC4VEC3N20UiPC7MATRIX4(&world[0], &world[1], &world[2], 0xFFFF0000, 0);
            }
            TestTriangle(capsule, contact, work.points);
        }
    }
}
