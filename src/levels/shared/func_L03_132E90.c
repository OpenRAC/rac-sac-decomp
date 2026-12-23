/* func_L03_132E90 -- 760 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the offset from the frame position to a point, brings it into the
 * space of the object matrix and makes a horizontal unit heading from it.
 * When a hit was reported it brings the hit normal into the same space
 * without height. A head-on hit is reported by returning 1, a partial hit
 * removes the part of the heading that points into the surface and rescales
 * it, and a normal without horizontal part turns the heading by a quarter. It
 * then steps the orientation spring with the heading and returns the head-on
 * flag.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_1CE5F0.c.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Heading;

typedef struct {
    float basis[9];
    float spring[4];
} SpringObject;

typedef struct {
    unsigned char pad00[0x30];
    Vec3 position;
} Frame;

typedef struct {
    unsigned char pad00[0x0C];
    float spring[3];
} SpringConfig;

extern float sqrtf(float value);
extern void VEC_InvertMat3__FP7MATRIX3PC7MATRIX319HintOrthonormalEnum(float *out, const float *source, int flag);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(Vec3 *out, const float *matrix, const Vec3 *vector);
extern void NavCollision_Rotate__FP12NavCollisionP7MATRIX4PC4VEC2PC12SpringParams(SpringObject *object, Frame *frame, Heading *heading, float *spring);

static __inline__ void Sub(Vec3 *o, const Vec3 *a, const Vec3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ void SetLength2(float *v, float length)
{
    float l = v[0] * v[0] + v[1] * v[1];
    float n;

    if (!(l < 9.5367431640625e-07f)) {
        n = sqrtf(l);
        l = length / n;
        v[0] = l * v[0];
        v[1] = l * v[1];
    }
}

static __inline__ float NormalizeXZ(Vec3 *v, float length)
{
    float l, n;

    v->y = 0.0f;
    l = v->x * v->x + v->z * v->z;
    if (l < 9.5367431640625e-07f)
        return 0.0f;
    n = sqrtf(l);
    l = length / n;
    v->x = l * v->x;
    v->z = l * v->z;
    return n;
}

int func_L03_132E90(SpringObject *object, Frame *frame, const Vec3 *point,
                SpringConfig *config, int hit, const Vec3 *hitPoint, const Vec3 *normal)
{
    Vec3 direction;
    float heading[2];
    float matrix[12];
    Vec3 n;
    float inverse;
    int opposed;

    Sub(&direction, point, &frame->position);
    VEC_InvertMat3__FP7MATRIX3PC7MATRIX319HintOrthonormalEnum(matrix, object->basis, 0);
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&direction, matrix, &direction);
    inverse = 1.0f / sqrtf(direction.x * direction.x + direction.z * direction.z);
    heading[0] = inverse * direction.x;
    heading[1] = inverse * direction.z;
    opposed = 0;
    if (hit != 0) {
        float length;

        VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&n, matrix, normal);
        length = NormalizeXZ(&n, 1.0f);
        if (1.0e-5f < length) {
            float alignment = heading[0] * n.x + heading[1] * n.z;

            if (alignment <= -0.98480773f) {
                opposed = 1;
            } else if (alignment <= -0.17364818f) {
                heading[0] += n.x * -alignment;
                heading[1] += n.z * -alignment;
                SetLength2(heading, 1.0f);
            }
        } else {
            float z = -heading[1];
            heading[1] = heading[0];
            heading[0] = z;
        }
    }

    NavCollision_Rotate__FP12NavCollisionP7MATRIX4PC4VEC2PC12SpringParams(object, frame, (Heading *)heading, config->spring);
    return opposed;
}
