/* DanceSniperLaser_Spawn__FPC4VEC3T0bP4Moby -- 680 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns the laser shot of a sniper from one point to another: builds a matrix
 * that faces along the shot and keeps the length, the given flag and the owner.
 * The w components of the right and up rows are cleared twice, once with the row
 * and once with the whole matrix.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;


typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

struct Moby;

typedef struct LaserState {
    char pad_00[0x8];
    float length;                   /* 0x08 */
    struct Moby *owner;             /* 0x0C */
} LaserState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    LaserState *state;              /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

extern const VEC3 G_UpVector;
extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 9.53674316e-07f) {
        return 0.0f;
    }
    length = sqrtf(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross((VEC3 *)&m->right, up, (VEC3 *)&m->forward);
    m->right.w = 0.0f;
    Normalize((VEC3 *)&m->right);
    Cross((VEC3 *)&m->up, (VEC3 *)&m->forward, (VEC3 *)&m->right);
    m->up.w = 0.0f;
}

void DanceSniperLaser_Spawn__FPC4VEC3T0bP4Moby(const VEC3 *from, const VEC3 *to, int flag, Moby *owner)
{
    MATRIX4 mtx;
    float length;
    Moby *moby;

    CopyVector((VEC3 *)&mtx.pos, from);
    Subtract((VEC3 *)&mtx.forward, to, from);
    length = Normalize((VEC3 *)&mtx.forward);
    BuildBasis(&mtx, &G_UpVector);
    mtx.right.w = 0.0f;
    mtx.up.w = 0.0f;
    mtx.forward.w = 0.0f;
    mtx.pos.w = 1.0f;
    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x8E2666A6, 0, &mtx, 0);
    if (moby != 0) {
        LaserState *state = moby->state;

        moby->phase = flag;
        moby->timer = 0.0f;
        state->length = length;
        state->owner = owner;
    }
}
