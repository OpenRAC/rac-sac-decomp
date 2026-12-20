/* PLAYER_DepenSphere__FP6PLAYERPC4VEC4f -- 468 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes the player's body sphere out of a sphere of the given radius around a point, accumulating the displacement.
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_18_0483F0.c.
 */

typedef struct { float x, y, z; } Vec3;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[0x2C8 - 0x3C];
    Vec3 push;
} Obj;

extern float sqrtf(float x);

static __inline__ void Copy3(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Sub3(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Add3(Vec3 *d, Vec3 *a)
{
    d->x = d->x + a->x;
    d->y = d->y + a->y;
    d->z = d->z + a->z;
}

void PLAYER_DepenSphere__FP6PLAYERPC4VEC4f(Obj *self, Vec3 *p, float r)
{
    Vec3 body;
    Vec3 old;
    Vec3 delta;
    float px;
    float py;
    float pz;
    float dx;
    float dy;
    float dz;
    float len2;
    float s;
    float ny;
    int moved;

    Copy3(&body, &self->pos);
    r = r + 0.4000000059604645f;
    body.y = body.y + 0.75f;
    Copy3(&old, &body);
    px = p->x;
    py = p->y;
    pz = p->z;
    dx = body.x - px;
    dy = body.y - py;
    dz = body.z - pz;
    len2 = dx * dx + dy * dy + dz * dz;
    if (r * r <= len2) {
        moved = 0;
    } else {
        if (len2 < 1.0000001e-06f) {
            ny = body.y + r;
        } else {
            s = r * (1.0f / sqrtf(len2));
            ny = py + dy * s;
            body.x = px + dx * s;
            body.z = pz + dz * s;
        }
        body.y = ny;
        moved = 1;
    }
    if ((unsigned char)moved) {
        Sub3(&delta, &body, &old);
        Add3(&self->push, &delta);
    }
}
