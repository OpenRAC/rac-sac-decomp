/* PLAYER_LookAt__FP6PLAYERPC4VEC3 -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Projects the direction off the player's axis, normalises it into the
 * player's first vector and copies the vector block into the next two slots.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_03B210.c.
 */

extern float sqrtf(float);

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x10];
    Vec3 axis;             /* 0x10 */
    char pad1c[0xF8 - 0x1C];
    Vec4 a;                /* 0xF8 */
    Vec4 b;                /* 0x108 */
    Vec4 c;                /* 0x118 */
} PLAYER;

extern Vec4 G_ZeroVector;

static __inline__ float Dot3(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Reject(Vec3 *out, Vec3 *v, Vec3 *n)
{
    float t = Dot3(v, n);
    out->x = v->x - n->x * t;
    out->y = v->y - n->y * t;
    out->z = v->z - n->z * t;
}

static __inline__ void NormalizeTo(Vec4 *out, Vec3 *v)
{
    float len2 = Dot3(v, v);
    float inv;

    if (len2 < 9.5367431640625e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
}

void PLAYER_LookAt__FP6PLAYERPC4VEC3(PLAYER *p, Vec3 *v)
{
    Vec3 d;

    Reject(&d, v, &p->axis);
    NormalizeTo(&p->a, &d);
    p->b = p->a;
    p->c = G_ZeroVector;
}
