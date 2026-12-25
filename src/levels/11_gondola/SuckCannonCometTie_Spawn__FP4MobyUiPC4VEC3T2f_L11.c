/* SuckCannonCometTie_Spawn__FP4MobyUiPC4VEC3T2f -- 532 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a tie comet at a position, facing along a direction, and sets it up for the
 * moby that fired it. The w components of the right and up rows are cleared
 * twice, where the basis is built and again when the matrix is completed. The
 * result of the setup, the comet itself, is not used.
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
    VEC4 right;                         /* 0x00 */
    VEC4 up;                            /* 0x10 */
    VEC4 forward;                       /* 0x20 */
    VEC4 pos;                           /* 0x30 */
} MATRIX4;

struct Moby;

extern const VEC3 G_UpVector;
extern float sqrtf(float x);
extern struct Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, unsigned char flags);
extern struct Moby *SuckCannonCometShared_SpawnSetup__FP4MobyT0f(struct Moby *source, struct Moby *comet, float fullScale);

static __inline__ void Copy3(VEC4 *out, const VEC3 *in)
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
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float inverse;

    if (lengthSq < 9.5367431640625e-07f) {
        return;
    }
    inverse = 1.0f / sqrtf(lengthSq);
    v->x = v->x * inverse;
    v->y = v->y * inverse;
    v->z = v->z * inverse;
}

/* Builds the right and up rows from the forward row. */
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

struct Moby *SuckCannonCometTie_Spawn__FP4MobyUiPC4VEC3T2f(struct Moby *source, unsigned int id, const VEC3 *pos, const VEC3 *direction, float fullScale)
{
    MATRIX4 matrix;
    struct Moby *comet;

    Copy3(&matrix.forward, direction);
    BuildBasis(&matrix, &G_UpVector);
    SetAffine(&matrix);
    Copy3(&matrix.pos, pos);
    comet = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xF3AEA8BD, id, &matrix, 0);
    if (comet != 0) {
        SuckCannonCometShared_SpawnSetup__FP4MobyT0f(source, comet, fullScale);
    }
    return comet;
}
