/* PowerupAmmoVehicle_InitGoToPlayer__FP4MobyP6PLAYER -- 520 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Puts the object in state 3 and stores the target in its link record. The
 * direction is then scaled to unit length and the former length is stored
 * after it.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_19BFF0.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 dir;
    float length;
} Motion;

typedef struct {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[9];
    unsigned char state;
    char pad_46[0xE];
    Motion *motion;
    void **link;
} Obj;

extern Vec3 G_UpVector;
extern float D_L08_00223570;
extern int rand(void);
extern float sqrtf(float x);

static __inline__ void Scale3(Vec3 *d, const Vec3 *a, float k)
{
    d->x = a->x * k;
    d->y = a->y * k;
    d->z = a->z * k;
}

static __inline__ void Sub3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Cross3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static __inline__ void AddScaled(Vec3 *d, const Vec3 *a, float k)
{
    d->x += a->x * k;
    d->y += a->y * k;
    d->z += a->z * k;
}
static __inline__ float Jitter(float base, float spread)
{
    return (float)rand() * 4.656612873077393e-10f * spread + base;
}

static __inline__ float Normalize3(Vec3 *v)
{
    float len2;
    float len;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return 0.0f;
    }
    len = sqrtf(len2);
    inv = 1.0f / len;
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
    return len;
}

void PowerupAmmoVehicle_InitGoToPlayer__FP4MobyP6PLAYER(Obj *o, Obj *target)
{
    Motion *motion;


    o->state = 3;
    motion = o->motion;
    *o->link = target;
    Scale3(&motion->dir, &G_UpVector, 3.0f * (1.0f / 25.0f));
    if (target != 0) {
        Vec3 offset;
        Vec3 side;

        Sub3(&offset, &target->pos, &o->pos);
        Cross3(&side, &G_UpVector, &offset);
        AddScaled(&motion->dir, &side, Jitter(D_L08_00223570, 0.0f));
    }
    motion->length = Normalize3(&motion->dir);
}
