/* PhoneBooth_VendorCB__FPv -- 524 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Vendor callback of the phone booth: turns the player to face the way the booth faces,
 * and puts the booth into another mode with the animation that goes with it.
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

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern const VEC3 G_UpVector;
extern PLAYER *g_pActivePlayer;

extern float sqrtf(float x);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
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
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float inverse;

    if (square < 9.5367431640625e-07f) {
        return;
    }
    inverse = 1.0f / sqrtf(square);
    v->x = v->x * inverse;
    v->y = v->y * inverse;
    v->z = v->z * inverse;
}

/* Builds an upright matrix around its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void SetPosition(MATRIX4 *m, const VEC3 *pos)
{
    m->pos.x = pos->x;
    m->pos.y = pos->y;
    m->pos.z = pos->z;
    m->pos.w = 1.0f;
}

void PhoneBooth_VendorCB__FPv(void *arg)
{
    Moby *self = arg;
    PLAYER *player;
    MATRIX4 matrix;

    self->mode = 7;
    player = g_pActivePlayer;
    matrix.forward.w = 0.0f;
    Copy(&matrix.forward, &self->matrix.forward);
    BuildBasis(&matrix, &G_UpVector);
    SetPosition(&matrix, &player->pos);
    PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &matrix);
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 4, 0.125f, 0, 1, 0.0f);
}
