/* ZillaChunk_Spawn__FP4VEC3T0 -- 1236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a chunk of a random form at a position, facing a random direction, and
 * gives it a random spin axis, speed and life time. The w of the right and up
 * axes is cleared twice, as in the retail code.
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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int uid; /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[0x4];
    MobyForm *forms; /* 0x04 */
    char pad_08[0x40];
    unsigned char numForms; /* 0x48 */
} MobyType;

typedef struct ChunkState {
    VEC3 axis; /* 0x00 */
    VEC3 velocity; /* 0x0C */
} ChunkState;

typedef struct Moby {
    char pad_00[0x58];
    ChunkState *state; /* 0x58 */
    char pad_5C[0x14];
    float timer; /* 0x70 */
} Moby;

typedef struct Range {
    float min;
    float max;
} Range;

extern MobyType *D_L05_0020399C;
extern const Range D_L05_00239290;
extern const Range D_L05_002392A0;
extern const VEC3 G_UpVector;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const MobyType *type, unsigned int uid, const MATRIX4 *mtx, unsigned int flags, void *data);

static __inline__ int RandomInt(int count)
{
    return count ? rand() % count : 0;
}

static __inline__ float RandomInRange(float min, float max)
{
    float span = max - min;

    return min + span * (rand() * 4.65661287e-10f);
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (len2 < 9.5367431640625e-07f)
        return;
    scale = 1.0f / sqrtf(len2);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

/* Fills the other two axes of a matrix whose forward axis is set. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, (const VEC4 *)up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

/* Sine of an angle in [-pi, pi] from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

/* Picks a random unit vector. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float cosine;
    float sine;
    float ring;

    out->z = rand() * (1.0f / 1073741824.0f) - 1.0f;
    angle = rand() * (3.1415927f / 1073741824.0f) - 3.1415927f;
    cosine = cosf(angle);
    sine = SineOf(angle, cosine);
    ring = sqrtf(1.0f - out->z * out->z);
    out->x = cosine * ring;
    out->y = sine * ring;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

void ZillaChunk_Spawn__FP4VEC3T0(const VEC3 *velocity, const VEC3 *position)
{
    if (D_L05_0020399C != 0) {
        MATRIX4 mtx;
        Moby *chunk;
        int form;

        Copy((VEC3 *)&mtx.pos, position);
        RandomDirection((VEC3 *)&mtx.forward);
        BuildBasis(&mtx, &G_UpVector);
        SetAffine(&mtx);
        form = RandomInt(D_L05_0020399C->numForms);
        chunk = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(
            D_L05_0020399C, D_L05_0020399C->forms[form].uid, &mtx, 0xFF, 0);
        if (chunk != 0) {
            ChunkState *state = chunk->state;

            RandomDirection(&state->axis);
            Scale(&state->velocity, velocity, RandomInRange(D_L05_002392A0.min, D_L05_002392A0.max));
            chunk->timer = RandomInRange(D_L05_00239290.min, D_L05_00239290.max);
        }
    }
}
