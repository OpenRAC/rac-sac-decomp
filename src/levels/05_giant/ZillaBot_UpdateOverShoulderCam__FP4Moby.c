/* ZillaBot_UpdateOverShoulderCam__FP4Moby -- 892 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the boss camera behind the player, on the line from the boss through the
 * player, and turns it towards a point above the player.
 * The w component of the look-at point is set and never read.
 * The w components of the three axes are cleared twice, once while the axes are built
 * and once when the matrix is completed.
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
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby; /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_UpVector;
extern MATRIX4 D_L05_00337550;
extern float D_L05_00336C64;

extern float sqrtf(float x);

/* Scales a vector to unit length and returns the length it had. */
static __inline__ float Normalize2(VEC2 *v)
{
    float one = 1.0f;
    float scale = v->x * v->x + v->y * v->y;
    float length;

    if (scale < 9.5367431640625e-07f) {
        return 0.0f;
    }
    length = sqrtf(scale);
    scale = one / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    return length;
}

/* Takes the horizontal offset between two points. */
static __inline__ void SubtractXZ(VEC2 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

static __inline__ void Place(VEC4 *out, const VEC4 *base, const VEC2 *direction, float distance)
{
    out->x = base->x + direction->x * distance;
    out->z = base->z + direction->y * distance;
}

/* Extends a point to four components. */
static __inline__ void SetPoint(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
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

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    m->forward = *forward;
    m->forward.w = 0.0f;
    Cross(&m->right, up, forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

/* Turns a matrix towards a point, keeping it upright. */
static __inline__ void LookAt(MATRIX4 *m, const VEC4 *target, const VEC3 *up)
{
    Subtract(&m->forward, target, &m->pos);
    Normalize(&m->forward);
    BuildBasis(m, &m->forward, up);
}

/* Raises a camera to a height and aims it above a player. */
static __inline__ void AimAtPlayer(MATRIX4 *m, const PLAYER *player)
{
    VEC4 target;

    m->pos.y = D_L05_00336C64;
    SetPoint(&target, &player->moby->matrix.pos);
    target.y += 6.0f;
    LookAt(m, &target, &G_UpVector);
}

void ZillaBot_UpdateOverShoulderCam__FP4Moby(Moby *self)
{
    PLAYER *player = g_pActivePlayer;
    VEC2 direction;

    SubtractXZ(&direction, &player->moby->matrix.pos, &self->matrix.pos);
    Normalize2(&direction);
    Place(&D_L05_00337550.pos, &player->moby->matrix.pos, &direction, 25.0f);
    AimAtPlayer(&D_L05_00337550, player);
    SetAffine(&D_L05_00337550);
}
