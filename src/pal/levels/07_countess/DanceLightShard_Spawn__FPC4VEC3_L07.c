/* DanceLightShard_Spawn__FPC4VEC3 -- 448 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates a light shard at the given position with a random size and a random
 * fall speed.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;    /* 0x00 */
    VEC4 forward;  /* 0x10 */
    VEC4 up;       /* 0x20 */
    VEC4 pos;      /* 0x30 */
} MATRIX4;

typedef struct LightShardState {
    float speed;              /* 0x00 */
} LightShardState;

typedef struct Moby {
    MATRIX4 matrix;           /* 0x00 */
    char pad_40[0x18];
    LightShardState *state;   /* 0x58 */
} Moby;

extern const MATRIX4 g_identityMatrix;
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);
extern int rand(void);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ float Random(float range, float base)
{
    return rand() * 4.65661287e-10f * range + base;
}

void DanceLightShard_Spawn__FPC4VEC3(const VEC3 *pos)
{
    MATRIX4 m;
    Moby *shard;

    CopyMatrix(&m, &g_identityMatrix);
    m.pos.x = pos->x;
    m.pos.y = pos->y;
    m.pos.z = pos->z;
    shard = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x700836D0, 0x700836D0, &m, 0);
    if (shard != 0) {
        LightShardState *state;
        float size = Random(0.25f, 0.1f);

        Scale(&shard->matrix.right, size);
        Scale(&shard->matrix.forward, size);
        Scale(&shard->matrix.up, size);
        state = shard->state;
        state->speed = Random(1.0f / 50.0f, 1.0f / 50.0f);
    }
}
