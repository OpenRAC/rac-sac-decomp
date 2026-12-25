/* FlameThrowerPenFireball_Spawn__FP4VEC4T0ffb -- 608 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a fireball at a position, turned upright into its flying direction,
 * and starts it with the given speed and scale at a random age below 0.6
 * seconds. Returns the new object, or null.
 * The w components of the first two axes are cleared twice, and that of the
 * forward axis is copied from the direction before it is cleared.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct FireballState {
    float speed;                            /* 0x00 */
    float field_04;
    float field_08;
    float field_0C;
    float field_10;
    float scale;                            /* 0x14 */
    unsigned char field_18;
} FireballState;

typedef struct Moby {
    char pad_00[0x58];
    FireballState *state;                   /* 0x58 */
    char pad_5C[0x14];
    float age;                              /* 0x70 */
} Moby;

extern const VEC3 G_UpVector;
extern float sqrtf(float x);
extern int rand(void);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned type, unsigned id, const MATRIX4 *m, int n);

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    Copy(&m->forward, forward);
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void SetPosition(MATRIX4 *m, const VEC4 *pos)
{
    m->pos.w = 1.0f;
    m->pos.x = pos->x;
    m->pos.y = pos->y;
    m->pos.z = pos->z;
}

static __inline__ void ClearW(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
}

Moby *FlameThrowerPenFireball_Spawn__FP4VEC4T0ffb(VEC4 *pos, VEC4 *direction, float speed, float scale, int flag)
{
    MATRIX4 m;
    Moby *moby;

    BuildBasis(&m, direction, &G_UpVector);
    SetPosition(&m, pos);
    ClearW(&m);
    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x73C8E5A9, 0x73C8E5A9, &m, 0);
    if (moby != 0) {
        FireballState *state = moby->state;

        moby->age = rand() * (1.0f / 2147483648.0f) * 0.6f;
        state->field_18 = flag;
        state->speed = speed;
        state->scale = scale;
        state->field_08 = 0.0f;
        state->field_0C = 0.0f;
        state->field_10 = 0.0f;
        state->field_04 = 0.0f;
    }
    return moby;
}
