/* TRIGGER_GetRandomPoint__FPC7TriggerP4VEC4 -- 628 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random point in the unit volume chosen by the emitter's shape byte:
 * a box from -1 to 1, a ball given by radius and two angles, or a cylinder
 * around the Y axis. Transforms the point by the emitter's matrix at +4 and
 * stores the world position through the second argument. Other shape values
 * transform an unset point.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_084EF0.c.
 */

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Mat4 {
    float m[16];
} Mat4;

typedef struct Emitter {
    char pad00[4];
    Mat4 matrix;
    char pad44[0x44];
    unsigned char shape;
} Emitter;

extern int rand(void);
extern float sinf(float x);
extern float cosf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(Vec3 *dst, const Mat4 *mat, const Vec3 *v);

static inline float RandRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * ((float)rand() * (1.0f / 2147483648.0f));
}

void TRIGGER_GetRandomPoint__FPC7TriggerP4VEC4(Emitter *e, Vec3 *dst)
{
    Vec3 v;

    switch (e->shape) {
    case 0:
        v.x = RandRange(-1.0f, 1.0f);
        v.y = RandRange(-1.0f, 1.0f);
        v.z = RandRange(-1.0f, 1.0f);
        break;
    case 1: {
        float r = RandRange(0.0f, 1.0f);
        float az = RandRange(0.0f, 6.2831855f);
        float pol = RandRange(0.0f, 3.1415927f);
        float s = sinf(pol);

        v.x = r * cosf(az) * s;
        v.y = r * cosf(pol);
        v.z = r * sinf(az) * s;
        break;
    }
    case 2: {
        float r = RandRange(0.0f, 1.0f);
        float az = RandRange(0.0f, 6.2831855f);

        v.x = r * cosf(az);
        v.y = RandRange(-1.0f, 1.0f);
        v.z = r * sinf(az);
        break;
    }
    }
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(dst, &e->matrix, &v);
}
