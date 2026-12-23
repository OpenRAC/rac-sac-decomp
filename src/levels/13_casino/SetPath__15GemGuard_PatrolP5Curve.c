/* SetPath__15GemGuard_PatrolP5Curve -- 476 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the patrol a new path: puts the guard on the first point, facing the
 * second one, and restarts the path from there.
 */

typedef struct VEC3 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
    float w; /* 0x0C */
} VEC4;

typedef struct CurvePoint {
    VEC3 pos; /* 0x00 */
    int hit;  /* 0x0C */
} CurvePoint;

typedef struct Curve {
    int unk_00;         /* 0x00 */
    CurvePoint *points; /* 0x04 */
} Curve;

typedef struct Moby {
    VEC4 right;   /* 0x00 */
    VEC4 up;      /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
    char pad_40[0x14];
    void *nav;    /* 0x54 */
} Moby;

typedef struct PathFollow {
    VEC4 pos;            /* 0x00 */
    unsigned char point; /* 0x10 */
} PathFollow;

typedef struct PatrolOwner {
    char pad_00[0xC];
    PathFollow *follow; /* 0x0C */
    Moby *moby;         /* 0x10 */
} PatrolOwner;

typedef struct GemGuard_Patrol {
    int unk_00;         /* 0x00 */
    PatrolOwner *owner; /* 0x04 */
    char pad_08[0x8];
    Curve *path;        /* 0x10 */
} GemGuard_Patrol;

extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(void *nav, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern float sqrtf(float x);

static __inline__ void Copy(float *out, const float *in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
}

static __inline__ void Add(float *out, const float *a, const float *b)
{
    out[0] = a[0] + b[0];
    out[1] = a[1] + b[1];
    out[2] = a[2] + b[2];
}

static __inline__ void Direction(float *out, const float *from, const float *to)
{
    out[0] = to[0] - from[0];
    out[1] = to[1] - from[1];
    out[2] = to[2] - from[2];
}

static __inline__ void Normalize(float *out, const float *v)
{
    float len2;
    float inv;

    len2 = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (len2 < 9.5367432e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    out[0] = v[0] * inv;
    out[1] = v[1] * inv;
    out[2] = v[2] * inv;
}

static __inline__ void Cross(float *out, const float *a, const float *b)
{
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

void SetPath__15GemGuard_PatrolP5Curve(GemGuard_Patrol *self, Curve *path)
{
    VEC4 dir;
    Moby *moby = self->owner->moby;
    PathFollow *follow = self->owner->follow;
    void *nav = moby->nav;

    self->path = path;
    follow->point = 0;
    Copy(&moby->pos.x, &path->points[0].pos.x);
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(nav, &moby->pos, 0, 4);
    Direction(&dir.x, &path->points[0].pos.x, &path->points[1].pos.x);
    Normalize(&dir.x, &dir.x);
    Add(&follow->pos.x, &path->points[0].pos.x, &dir.x);
    Copy(&moby->forward.x, &dir.x);
    Cross(&moby->right.x, &moby->up.x, &moby->forward.x);
}
