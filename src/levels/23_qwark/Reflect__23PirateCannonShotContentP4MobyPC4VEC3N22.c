/* Reflect__23PirateCannonShotContentP4MobyPC4VEC3N22 -- 616 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the cannon ball back: turns its axis around, off by a little in a random direction, and rebuilds the other two axes.
 * The retail also clears the last component of the right axis and copies that of the forward axis, then stores zero in both again at the end.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} Moby;

typedef struct PirateCannonShotContent PirateCannonShotContent;

extern int rand(void);
extern float sqrtf(float x);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, VEC3 *axis, float angle);

static __inline__ float RandomRange(float min, float max)
{
    float size = max - min;

    return (float)rand() * (1.0f / 2147483648.0f) * size + min;
}

static __inline__ void Negate(VEC4 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void AddScaled(VEC4 *v, const VEC3 *add, float scale)
{
    v->x += add->x * scale;
    v->y += add->y * scale;
    v->z += add->z * scale;
}

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lenSq < 9.53674316e-07f)) {
        float inv = 1.0f / sqrtf(lenSq);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static __inline__ void SetAffine(Moby *moby)
{
    moby->right.w = 0.0f;
    moby->up.w = 0.0f;
    moby->forward.w = 0.0f;
    moby->pos.w = 1.0f;
}

void Reflect__23PirateCannonShotContentP4MobyPC4VEC3N22(PirateCannonShotContent *self, Moby *moby, const VEC3 *pos, const VEC3 *normal, const VEC3 *dir)
{
    VEC4 forward;
    VEC3 offset;
    float angle;

    forward.w = 0.0f;
    Negate(&forward, &moby->forward);
    angle = RandomRange(0.0f, 6.28318548f);
    VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&offset, (const VEC3 *)&moby->up, (VEC3 *)&moby->forward, angle);
    AddScaled(&forward, &offset, 0.1f);
    Copy(&moby->forward, &forward);
    Cross(&moby->right, &moby->up, &moby->forward);
    moby->right.w = 0.0f;
    Normalize(&moby->right);
    Cross(&moby->up, &moby->forward, &moby->right);
    SetAffine(moby);
}
