/* Lvl04ChaseGondola_Spawn__FP4MobyT0P5Curvef -- 700 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a gondola at the start of a curve, level and facing along it. The height of
 * the direction is computed and then replaced by zero, as in the original.
 * The last component of the right and up axes is cleared twice, also as in the original.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    struct GondolaParams *params;   /* 0x54 */
    struct GondolaState *state;     /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct Curve {
    char pad_00[0x4];
    VEC4 *points;                   /* 0x04 */
} Curve;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0x10];
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct GondolaState {
    WorldGridTransientLink link;    /* 0x00 */
    Moby *unk_18;                   /* 0x18 */
    struct Curve *curve;            /* 0x1C */
    char pad_20[0xC];
    float speed;                    /* 0x2C */
    float effectTimer;              /* 0x30 */
    char pad_34[0x4];
    VEC3 velocity;                  /* 0x38 */
    VEC3 riderVelocity;             /* 0x44 */
    char pad_50[0xC];
    VEC4 careenDirection;           /* 0x5C */
    unsigned char effectOn;         /* 0x6C */
    char pad_6D[0x3];
    int careenSound;                /* 0x70 */
    int moveSound;                  /* 0x74 */
} GondolaState;

extern const VEC3 G_UpVector;
extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int form);

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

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

/* Completes an upright matrix around its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

Moby *Lvl04ChaseGondola_Spawn__FP4MobyT0P5Curvef(Moby *self, Moby *other, Curve *curve, float speed)
{
    MATRIX4 matrix;
    Moby *gondola;

    Subtract(&matrix.forward, &curve->points[1], &curve->points[0]);
    matrix.forward.y = 0.0f;
    Normalize(&matrix.forward);
    BuildBasis(&matrix, &G_UpVector);
    Copy3(&matrix.pos, &curve->points[0]);
    SetAffine(&matrix);
    gondola = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xA30B6DFC, 0xA30B6DFC, &matrix, 0);
    if (gondola != 0) {
        GondolaState *state = gondola->state;

        state->unk_18 = other;
        state->curve = curve;
        state->speed = speed;
    }
    return gondola;
}
