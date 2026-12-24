/* ZillaBotNinja_Spawn__FP4VEC3bT1 -- 940 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a ninja just above the given point, standing upright and facing the
 * player, and starts its first animation unless told otherwise.
 *
 * The retail code itself computes the up axis and then replaces it with (0, 1, 0).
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
    VEC4 row[4];                    /* 0x00 right, up, forward, position */
} MATRIX4;

typedef struct NinjaState {
    char pad_00[0x7A];
    unsigned char unk_7A;           /* 0x7A */
} NinjaState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    NinjaState *state;              /* 0x58 */
} Moby;

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x00 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_UpVector;
extern unsigned char D_L05_00203878;

extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id,
                                                const MATRIX4 *matrix, int flags);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);

static __inline__ void Set(VEC4 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.5367431640625e-07f)) {
        float inv = 1.0f / sqrtf(lengthSq);

        v->x = v->x * inv;
        v->y = v->y * inv;
        v->z = v->z * inv;
    }
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    m->row[2] = *forward;
    m->row[2].w = 0.0f;
    Cross(&m->row[0], up, forward);
    m->row[0].w = 0.0f;
    Normalize(&m->row[0]);
    Cross(&m->row[1], (const VEC3 *)&m->row[2], &m->row[0]);
    m->row[1].w = 0.0f;
}

/* Turns a matrix towards a point, keeping it upright. */
static __inline__ void LookAt(MATRIX4 *m, const VEC4 *target, const VEC3 *up)
{
    Subtract(&m->row[2], target, &m->row[3]);
    Normalize(&m->row[2]);
    BuildBasis(m, &m->row[2], up);
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->row[0].w = 0.0f;
    m->row[1].w = 0.0f;
    m->row[2].w = 0.0f;
    m->row[3].w = 1.0f;
}

void ZillaBotNinja_Spawn__FP4VEC3bT1(VEC3 *pos, int spawned, int flag)
{
    MATRIX4 matrix;
    VEC4 target;
    Moby *ninja;

    SetAffine(&matrix);
    Set(&matrix.row[3], pos->x, pos->y + 0.5f, pos->z);
    Copy(&target, &g_pActivePlayer->matrix.row[3]);
    target.y = matrix.row[3].y;
    LookAt(&matrix, &target, &G_UpVector);
    Set(&matrix.row[1], 0.0f, 1.0f, 0.0f);
    Normalize(&matrix.row[0]);

    ninja = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x3E24ECCB, 0x3E24ECCB, &matrix, spawned != 0);
    if (ninja != 0) {
        ninja->state->unk_7A = flag;
        if (!spawned)
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(ninja, 0x11, 0.125f, 0, 1, 0.0f);
    }
    D_L05_00203878 = 0;
}
