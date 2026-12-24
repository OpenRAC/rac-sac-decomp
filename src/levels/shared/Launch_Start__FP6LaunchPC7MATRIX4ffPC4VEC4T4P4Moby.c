/* Launch_Start__FP6LaunchPC7MATRIX4ffPC4VEC4T4P4Moby -- 524 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts throwing an object: picks the direction (given, away from a point, away from
 * the attacker or backwards), then applies the horizontal and vertical speed.
 * The retail code also clears the vertical speed before it sets it, and scales by a
 * random factor whose two limits are both 1.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct Launch {
    VEC4 velocity;                          /* 0x00 */
    float turnSpeed;                        /* 0x10 */
    float turnTime;                         /* 0x14 */
    float facing;                           /* 0x18: scale from velocity to facing direction */
} Launch;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
} Moby;

extern int G_levelId;
extern float D_L01_0024D194;                /* floor probe height, relative to the radius */

extern int rand(void);
extern float sqrtf(float x);

static __inline__ float RandRange(float lo, float hi)
{
    return rand() * 4.65661287e-10f * (hi - lo) + lo;
}

static __inline__ void Copy(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void SetLengthXZ(VEC4 *v, float size)
{
    float k = v->x * v->x + v->z * v->z;

    if (!(k < 9.53674316e-07f)) {
        float length = sqrtf(k);

        k = size / length;
        v->x = k * v->x;
        v->z = k * v->z;
    }
}

void Launch_Start__FP6LaunchPC7MATRIX4ffPC4VEC4T4P4Moby(Launch *self, const MATRIX4 *matrix, float speed, float lift, const VEC4 *from, const VEC4 *dir, const Moby *attacker)
{
    float scale;

    if (G_levelId == 21) {
        D_L01_0024D194 = 0.8f;
    }
    if (dir != 0) {
        Copy(&self->velocity, dir);
    } else if (from != 0) {
        Subtract(&self->velocity, &matrix->row[3], from);
    } else if (attacker != 0) {
        Subtract(&self->velocity, &matrix->row[3], &attacker->matrix.row[3]);
    } else {
        self->velocity.x = -matrix->row[2].x;
        self->velocity.z = -matrix->row[2].z;
    }
    self->velocity.y = 0.0f;
    SetLengthXZ(&self->velocity, 1.0f);
    scale = RandRange(1.0f, 1.0f);
    self->velocity.x *= scale * speed;
    self->velocity.z *= scale * speed;
    self->velocity.y = scale * lift;
    self->turnSpeed = 0.0f;
    self->turnTime = 0.0f;
    self->facing = -1.0f / speed;
}
