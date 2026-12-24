/* func_L01_016738 -- 720 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a body against a list of collision shapes placed by a matrix: each
 * sphere or box is moved into the body's space and handed to its own test, and
 * drawn when the debug switch is on. The original tests for shapes of type 4 on
 * their own and does nothing with them, and so does this source.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Shape {
    int type;                       /* 0x00 */
    VEC3 center;                    /* 0x04 */
    char pad_10[4];
    VEC3 size;                      /* 0x14 */
    char pad_20[8];
} Shape;

typedef struct Sphere {
    VEC3 center;                    /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

typedef struct Box {
    VEC3 axis[3];                   /* 0x00 */
    VEC3 center;                    /* 0x24 */
    VEC3 size;                      /* 0x30 */
} Box;

typedef struct Body {
    char pad_00[0x18];
    VEC3 origin;                    /* 0x18 */
} Body;

typedef struct EngineConfig {
    unsigned char field_00;         /* 0x00 */
    unsigned char drawCollision;    /* 0x01 */
} EngineConfig;

extern EngineConfig g_EC;

extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *matrix, const VEC3 *point);
extern void func_L01_045728(void *result, Body *body, const Box *box);
extern void func_L01_046820(void *result, Body *body, const Sphere *sphere);
extern void DEBUGDRAW_DrawBoxSC__FPC7MATRIX4PC4VEC3T1Ui(const MATRIX4 *matrix, const VEC3 *size, const VEC3 *center, unsigned int color);
extern void DEBUGDRAW_DrawSphere__FPC4VEC3fUi(const VEC3 *center, float radius, unsigned int color);

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, float scale, const VEC3 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void TestBox(void *result, Body *body, const Shape *shape, const MATRIX4 *matrix, float scale)
{
    Box box;
    float inverse = 1.0f / scale;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&box.center, matrix, &shape->center);
    Subtract(&box.center, &box.center, &body->origin);
    Scale(&box.axis[0], inverse, (const VEC3 *)&matrix->row[0]);
    Scale(&box.axis[1], inverse, (const VEC3 *)&matrix->row[1]);
    Scale(&box.axis[2], inverse, (const VEC3 *)&matrix->row[2]);
    Scale(&box.size, scale, &shape->size);
    func_L01_045728(result, body, &box);
    if (g_EC.drawCollision)
        DEBUGDRAW_DrawBoxSC__FPC7MATRIX4PC4VEC3T1Ui(matrix, &shape->size, &shape->center, 0xFFFF0000);
}

static __inline__ void TestSphere(void *result, Body *body, const Shape *shape, const MATRIX4 *matrix, float scale)
{
    Sphere sphere;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&sphere.center, matrix, &shape->center);
    Subtract(&sphere.center, &sphere.center, &body->origin);
    sphere.radius = shape->size.x * scale;
    func_L01_046820(result, body, &sphere);
    if (g_EC.drawCollision)
        DEBUGDRAW_DrawSphere__FPC4VEC3fUi(&sphere.center, sphere.radius, 0xFFFF0000);
}

void func_L01_016738(void *result, Body *body, const Shape *shapes, int count, const MATRIX4 *matrix)
{
    float scale = Length((const VEC3 *)&matrix->row[0]);
    const Shape *end = shapes + count;

    for (; shapes != end; shapes++) {
        switch (shapes->type) {
        case 4:
            break;
        case 5:
            TestBox(result, body, shapes, matrix, scale);
            break;
        case 0:
            TestSphere(result, body, shapes, matrix, scale);
            break;
        }
    }
}
