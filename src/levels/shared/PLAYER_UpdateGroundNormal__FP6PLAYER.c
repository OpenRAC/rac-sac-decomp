/* PLAYER_UpdateGroundNormal__FP6PLAYER -- 904 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Eases the player's up vector toward the ground normal and rebuilds the matrix of his
 * moby from it, keeping the heading and taking the position of the player. As in the
 * retail code, the whole matrix is copied to the moby, including components that were
 * never set, and its rows are then written again.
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

extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int n);
extern void GU_AccelDescel__FPffT0fff(float *value, float target, float *speed, float accel, float decel, float maxSpeed);
extern void func_L01_17E7F8(PLAYER *self, float angle);
extern float sqrtf(float x);

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (lengthSq < 9.5367431640625e-07f)
        return;
    inv = 1.0f / sqrtf(lengthSq);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void SetVector(VEC4 *out, const VEC3 *v, float w)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = w;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *m)
{
    out->row[2].x = m->row[2].x;
    out->row[2].y = m->row[2].y;
    out->row[2].z = m->row[2].z;
    out->row[2].w = m->row[2].w;
    out->row[0].x = m->row[0].x;
    out->row[0].y = m->row[0].y;
    out->row[0].z = m->row[0].z;
    out->row[0].w = m->row[0].w;
    out->row[1].x = m->row[1].x;
    out->row[1].y = m->row[1].y;
    out->row[1].z = m->row[1].z;
    out->row[1].w = m->row[1].w;
    out->row[3].x = m->row[3].x;
    out->row[3].y = m->row[3].y;
    out->row[3].z = m->row[3].z;
    out->row[3].w = m->row[3].w;
}

void PLAYER_UpdateGroundNormal__FP6PLAYER(PLAYER *self)
{
    MATRIX4 matrix;
    EasedVector *up = &self->up;
    float angle;
    int i;

    angle = __builtin_fabsf(VEC_AngleBetweenVectors__FPC4VEC3T0b((VEC3 *)&up->value, (VEC3 *)&up->target, 1));
    if (angle < 3.12413931f) {
        GU_AccelDescel__FPffT0fff(&up->value.x, up->target.x, &up->speed.x, up->accel, up->decel, up->maxSpeed);
        GU_AccelDescel__FPffT0fff(&up->value.y, up->target.y, &up->speed.y, up->accel, up->decel, up->maxSpeed);
        GU_AccelDescel__FPffT0fff(&up->value.z, up->target.z, &up->speed.z, up->accel, up->decel, up->maxSpeed);
    } else {
        func_L01_17E7F8(self, angle);
    }
    Normalize(&up->value);
    up->value.w = 0.0f;

    Copy4(&matrix.row[1], &up->value);
    Cross(&matrix.row[0], &matrix.row[1], &self->moby->matrix.row[2]);
    Normalize(&matrix.row[0]);
    Cross(&matrix.row[2], &matrix.row[0], &matrix.row[1]);
    CopyMatrix(&self->moby->matrix, &matrix);
    for (i = 0; i < 3; i++) {
        SetVector(&self->moby->matrix.row[i], (const VEC3 *)&matrix.row[i], 0.0f);
    }
    SetVector(&self->moby->matrix.row[3], &self->pos, 1.0f);
}
