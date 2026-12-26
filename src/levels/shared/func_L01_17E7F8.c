/* func_L01_17E7F8 -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the player's up vector toward the ground normal by an eased angle step and makes its
 * length one again. The turn starts from a copy that is moved a little on every axis, so that
 * a rotation axis exists even when the two vectors point in opposite directions.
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
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

typedef struct EasedVector {
    VEC4 value;                     /* 0x00 */
    VEC4 target;                    /* 0x10 */
    VEC4 speed;                     /* 0x20 */
    float accel;                    /* 0x30 */
    float decel;                    /* 0x34 */
    float maxSpeed;                 /* 0x38 */
} EasedVector;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x1B0];
    EasedVector up;                 /* 0x1EC */
    char pad_228[0x38];
    Moby *moby;                     /* 0x260 */
} PLAYER;

extern void GU_AccelDescel_Ang__FPffT0fff(float *value, float target, float *speed, float accel, float decel, float maxSpeed);
extern void func_L01_17C478(VEC4 *out, const VEC4 *vector, const VEC4 *other, float angle);
extern float sqrtf(float x);

static __inline__ void Offset(VEC4 *out, const VEC4 *v, float amount)
{
    out->x = v->x + amount;
    out->y = v->y + amount;
    out->z = v->z + amount;
    out->w = 0.0f;
}

static __inline__ void NormalizeSafe(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (lengthSq < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(lengthSq);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

void func_L01_17E7F8(PLAYER *self, float angle)
{
    VEC4 nudged;
    float step;
    const VEC4 *from = &self->up.value;

    Offset(&nudged, from, 0.001f);
    from = &nudged;
    step = 0.0f;
    GU_AccelDescel_Ang__FPffT0fff(&step, angle, &self->up.speed.x, self->up.accel, self->up.decel, self->up.maxSpeed);
    func_L01_17C478(&self->up.value, from, &self->up.target, step);
    NormalizeSafe(&self->up.value);
}
