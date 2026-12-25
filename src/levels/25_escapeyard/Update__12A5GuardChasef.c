/* Update__12A5GuardChasef -- 644 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the arena pursuit and turns the guard to face its target: the direction
 * keeps the height of the old forward axis, and the matrix is rebuilt from it.
 * The height difference to the target is stored and then replaced by the height
 * of the forward axis without being read.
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

typedef struct Moby {
    VEC4 right;             /* 0x00 */
    VEC4 up;                /* 0x10 */
    VEC4 forward;           /* 0x20 */
    VEC4 pos;               /* 0x30 */
} Moby;

typedef struct GuardContent {
    char pad_00[0x10];
    Moby *moby;             /* 0x10 */
} GuardContent;

typedef struct A5GuardChase {
    int unk_00;
    GuardContent *content;  /* 0x04 */
} A5GuardChase;

extern void Update__11ArenaPursuef(A5GuardChase *self, float dt);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern float sqrtf(float x);
extern const VEC3 G_UpVector;

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void NormalizeOr(VEC3 *v, const VEC3 *fallback)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (len2 < 9.5367431640625e-07f) {
        Copy(v, fallback);
    } else {
        float inv = 1.0f / sqrtf(len2);

        v->x = inv * v->x;
        v->y = inv * v->y;
        v->z = inv * v->z;
    }
}

static __inline__ void Normalize(VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

void Update__12A5GuardChasef(A5GuardChase *self, float dt)
{
    Moby *moby = self->content->moby;
    VEC3 dir;

    Update__11ArenaPursuef(self, dt);
    Sub(&dir, ENEMYTARGET_GetTargetPos__FUi(0), (VEC3 *)&moby->pos);
    dir.y = moby->forward.y;
    NormalizeOr(&dir, (VEC3 *)&moby->forward);
    Copy((VEC3 *)&moby->forward, &dir);
    Cross((VEC3 *)&moby->right, &G_UpVector, (VEC3 *)&moby->forward);
    moby->right.w = 0.0f;
    Normalize((VEC3 *)&moby->right);
    Cross((VEC3 *)&moby->up, (VEC3 *)&moby->forward, (VEC3 *)&moby->right);
    moby->up.w = 0.0f;
}
