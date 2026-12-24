/* DamSpongeAttack_Spawn__FPC4VEC4 -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the shock wave of a sponge attack at the given place, with nothing hit yet.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct DamSpongeAttackState {
    struct Moby *hits[8];           /* 0x00 */
    unsigned int numHits;           /* 0x20 */
} DamSpongeAttackState;

typedef struct Moby {
    char pad_00[0x58];
    DamSpongeAttackState *state;    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

struct MobyType;

extern const MATRIX4 g_identityMatrix;
extern struct MobyType *D_L27_0020BAAC;
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const struct MobyType *type, unsigned int uid,
    const MATRIX4 *mtx, unsigned int flags, void *data);

static __inline__ void CopyMatrix(MATRIX4 *dst, const MATRIX4 *src)
{
    dst->up.x = src->up.x;
    dst->up.y = src->up.y;
    dst->up.z = src->up.z;
    dst->up.w = src->up.w;
    dst->right.x = src->right.x;
    dst->right.y = src->right.y;
    dst->right.z = src->right.z;
    dst->right.w = src->right.w;
    dst->forward.x = src->forward.x;
    dst->forward.y = src->forward.y;
    dst->forward.z = src->forward.z;
    dst->forward.w = src->forward.w;
    dst->pos.x = src->pos.x;
    dst->pos.y = src->pos.y;
    dst->pos.z = src->pos.z;
    dst->pos.w = src->pos.w;
}

void DamSpongeAttack_Spawn__FPC4VEC4(const VEC4 *pos)
{
    MATRIX4 mtx;
    Moby *moby;

    CopyMatrix(&mtx, &g_identityMatrix);
    mtx.pos.x = pos->x;
    mtx.pos.y = pos->y;
    mtx.pos.z = pos->z;
    moby = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L27_0020BAAC, 0, &mtx, 0xFF, 0);
    if (moby != 0) {
        DamSpongeAttackState *state = moby->state;

        state->numHits = 0;
        moby->timer = 0.0f;
    }
}
