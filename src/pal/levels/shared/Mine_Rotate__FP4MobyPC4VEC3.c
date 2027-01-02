/* Mine_Rotate__FP4MobyPC4VEC3 -- 872 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Turns a mine around the given axis, then rebuilds its axes at the scale
 * that belongs to its mode.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    float m[3][4];
} MATRIX3;

typedef struct Moby {
    VEC3 left; /* 0x00 */
    float pad_0C;
    VEC3 up; /* 0x10 */
    float pad_1C;
    VEC3 forward; /* 0x20 */
    float pad_2C;
    char pad_30[0x15];
    unsigned char mode; /* 0x45 */
} Moby;

extern float sqrtf(float x);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *m, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(void *out, const void *in, const MATRIX3 *rotation);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ unsigned char GetDirection(VEC3 *out, const VEC3 *v)
{
    float lengthSquared = LengthSquared(v);
    float scale;

    if (lengthSquared < 9.53674316e-07f)
        return 0;
    scale = 1.0f / sqrtf(lengthSquared);
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
    return 1;
}

static __inline__ unsigned char Normalize(VEC3 *v)
{
    float lengthSquared = LengthSquared(v);
    float length;

    if (lengthSquared < 9.53674316e-07f)
        return 0;
    length = sqrtf(lengthSquared);
    Scale(v, 1.0f / length);
    return 1;
}

void Mine_Rotate__FP4MobyPC4VEC3(Moby *self, const VEC3 *direction)
{
    VEC3 axis;
    MATRIX3 rotation;
    float scale;

    Copy(&axis, direction);
    if (GetDirection(&axis, &axis)) {
        VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, &axis, 5.0f * (1.0f / 25.0f));
        VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(self, self, &rotation);
    }
    Normalize(&self->forward);
    Normalize(&self->up);
    Normalize(&self->left);
    scale = 3.0f;
    if (self->mode == 3)
        scale = 3.8f;
    Scale(&self->left, scale);
    Scale(&self->up, scale);
    Scale(&self->forward, scale);
}
