/* PlayerTurretShot_Update__FP4Mobyf -- 776 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ages a turret shot and moves it along its direction, testing the travelled
 * segment for hits. When its life is over it creates the end effect, facing
 * against the direction of flight.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_164968.c.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;
    VEC4 up;
    VEC4 at;
    VEC4 pos;
} MATRIX4;

typedef struct ShotState {
    int unk_00;
    float life;  /* 0x04 */
    float speed; /* 0x08 */
} ShotState;

typedef struct Moby {
    VEC4 dir;
    char pad10[0x20];
    VEC4 pos; /* 0x30 */
    char pad40[0x18];
    ShotState *state; /* 0x58 */
    char pad5C[0x14];
    float age; /* 0x70 */
} Moby;

extern const VEC4 G_UpVector;

extern float sqrtf(float x);
extern void func_L14_10AF38(Moby *self, MATRIX4 *frame);
extern int func_L14_10AFB0(Moby *self, const VEC4 *from, const VEC4 *to, float dist);

static __inline__ void Copy(VEC4 *d, VEC4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ void Neg(VEC4 *d, VEC4 *s)
{
    d->x = -s->x;
    d->y = -s->y;
    d->z = -s->z;
}

static __inline__ void AddScaled(VEC4 *d, VEC4 *a, VEC4 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367432e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void Cross(VEC4 *d, const VEC4 *a, const VEC4 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Orient(MATRIX4 *m)
{
    Cross(&m->right, &G_UpVector, &m->at);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->at, &m->right);
    m->up.w = 0.0f;
}

void PlayerTurretShot_Update__FP4Mobyf(Moby *self, float step)
{
    union {
        MATRIX4 frame;
        VEC4 path[2];
    } u;
    float dist;

    self->age = self->age + step;
    if (self->age >= self->state->life) {
        Copy(&u.frame.pos, &self->pos);
        Neg(&u.frame.at, &self->dir);
        Normalize(&u.frame.at);
        Orient(&u.frame);
        func_L14_10AF38(self, &u.frame);
    } else {
        dist = self->state->speed * step;
        Copy(&u.path[0], &self->pos);
        AddScaled(&self->pos, &self->pos, &self->dir, dist);
        Copy(&u.path[1], &self->pos);
        func_L14_10AFB0(self, &u.path[0], &u.path[1], dist);
    }
}
