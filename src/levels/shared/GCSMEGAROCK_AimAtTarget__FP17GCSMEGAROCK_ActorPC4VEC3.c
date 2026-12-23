/* GCSMEGAROCK_AimAtTarget__FP17GCSMEGAROCK_ActorPC4VEC3 -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the unit direction from the actor to a point. When the two points
 * almost coincide the old direction is kept.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_10D358.c.
 */

struct V3 {
    float x, y, z;
};
struct Obj {
    char pad0[0x22C];
    struct V3 pos;
    char pad1[0x394 - 0x238];
    struct V3 dir;
};
extern float sqrtf(float x);

static __inline__ void Sub3(struct V3 *d, struct V3 *a, struct V3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Scale3(struct V3 *d, struct V3 *a, float k)
{
    d->x = k * a->x;
    d->y = k * a->y;
    d->z = k * a->z;
}

static __inline__ void Normalize3(struct V3 *d, struct V3 *v)
{
    float square;
    float inv;

    square = v->x * v->x + v->y * v->y + v->z * v->z;
    if (square < 9.5367431640625e-07f)
        return;
    inv = 1.0f / sqrtf(square);
    Scale3(d, v, inv);
}

void GCSMEGAROCK_AimAtTarget__FP17GCSMEGAROCK_ActorPC4VEC3(struct Obj *o, struct V3 *target)
{
    struct V3 offset;

    Sub3(&offset, target, &o->pos);
    Normalize3(&o->dir, &offset);
}
