/* MAGNABOOTS_CalcSpeed__FP7RATCHET -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Measures how far the player moved since the last call, without the part along
 * the stored axis, and keeps the current position for the next call.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_0548B8.c.
 */

struct VEC4 {
    float x, y, z, w;
};
struct Moby {
    char pad[0x30];
    struct VEC4 pos;
};
struct RATCHET {
    char pad0[0x1EC];
    struct VEC4 axis;
    char pad1[0x260 - 0x1FC];
    struct Moby *moby;
    char pad2[0xCC0 - 0x264];
    struct VEC4 pos;
    char pad3[0xCE4 - 0xCD0];
    float speed;
};
extern float sqrtf(float x);

static __inline__ void Sub3(float *r, float *a, float *b)
{
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
    r[2] = a[2] - b[2];
}

static __inline__ float Dot3(float *a, float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static __inline__ void Scale3(float *r, float *a, float s)
{
    r[0] = s * a[0];
    r[1] = s * a[1];
    r[2] = s * a[2];
}

static __inline__ void Copy4(struct VEC4 *d, struct VEC4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ float Length3(float *a)
{
    return sqrtf(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]);
}

void MAGNABOOTS_CalcSpeed__FP7RATCHET(struct RATCHET *self)
{
    float d[3];
    float p[3];

    Sub3(d, &self->moby->pos.x, &self->pos.x);
    Scale3(p, &self->axis.x, Dot3(d, &self->axis.x));
    Sub3(d, d, p);
    self->speed = Length3(d);
    Copy4(&self->pos, &self->moby->pos);
}
