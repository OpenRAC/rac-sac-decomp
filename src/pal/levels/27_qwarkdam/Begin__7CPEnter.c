/* Begin__7CPEnter -- 980 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Orients the moby to face a target taken from its model data and builds
 * an orthonormal basis, then sets up a scaled direction vector.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Node38 {
    char pad_00[4];
    float *m;                   /* 0x04 */
} Node38;

typedef struct Obj54 {
    char pad_00[0x38];
    Node38 *node;               /* 0x38 */
} Obj54;

typedef struct Moby {
    VEC3 right;                 /* 0x00 */
    int right_w;                /* 0x0C */
    VEC3 up;                    /* 0x10 */
    int up_w;                   /* 0x1C */
    VEC3 fwd;                   /* 0x20 */
    int fwd_w;                  /* 0x2C */
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x18];
    Obj54 *obj;                 /* 0x54 */
    char pad_58[0xC];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct Dir {
    VEC3 v;                     /* 0x00 */
    int w;                      /* 0x0C */
    char b;                     /* 0x10 */
} Dir;

typedef struct Ctx {
    char pad_00[0xC];
    Dir *dir;                   /* 0x0C */
    Moby *moby;                 /* 0x10 */
} Ctx;

typedef struct State {
    char pad_00[4];
    Ctx *ctx;                   /* 0x04 */
} State;

extern VEC3 G_UpVector;
extern float sqrtf(float x);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *m, unsigned int a, float f);

static __inline__ void Sub(VEC3 *out, VEC3 *a, VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC3 *out, VEC3 *a, VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Normalize(VEC3 *v)
{
    float l2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float len, inv;

    if (l2 < 9.5367431640625e-07f) {
        return 0.0f;
    }
    len = sqrtf(l2);
    inv = 1.0f / len;
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
    return len;
}

void Begin__7CPEnter(State *self)
{
    Moby *moby = self->ctx->moby;
    Dir *dir = self->ctx->dir;
    Obj54 *obj = moby->obj;
    VEC3 *p0;
    VEC3 *p1;
    VEC3 *pos;
    VEC3 *up;
    VEC3 t;
    float len, scale;

    moby->flags |= 0x400;
    MOBY_SnapMobyAnim__FP4MobyUif(moby, 6, 0.0f);
    p0 = (VEC3 *)obj->node->m;
    p1 = (VEC3 *)((char *)p0 + 0x10);
    pos = &moby->pos;
    up = &G_UpVector;

    pos->x = p0->x;
    pos->y = p0->y;
    pos->z = p0->z;

    t.x = p1->x;
    t.z = p1->z;
    t.y = moby->pos.y;
    Sub(&moby->fwd, &t, pos);
    Normalize(&moby->fwd);
    moby->fwd_w = 0;

    Cross(&moby->right, up, &moby->fwd);
    moby->right_w = 0;
    Normalize(&moby->right);

    Cross(&moby->up, &moby->fwd, &moby->right);
    moby->up_w = 0;

    Sub(&dir->v, p1, p0);
    len = Normalize(&dir->v);
    dir->b = 0;
    dir->w = 0;
    scale = len / 3.5f * (1.0f / 25.0f);
    dir->v.x = dir->v.x * scale;
    dir->v.y = dir->v.y * scale;
    dir->v.z = dir->v.z * scale;
}
