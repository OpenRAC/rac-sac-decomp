/* HoloMonocleMark_Spawn__FPC16MonocleEnemyInfoP4Moby -- 628 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the mark at a target's place, squares its axes up and attaches its
 * effect to the target. Returns the mark.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

struct MonocleEnemyInfo;

typedef struct MarkState {
    char pad_00[0x10];
    const struct MonocleEnemyInfo *info; /* 0x10 */
    struct Moby *target;            /* 0x14 */
} MarkState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    MarkState *state;               /* 0x58 */
} Moby;

extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, unsigned char count);
extern void Spawn__21HoloMonocleMarkEffectP4MobyT1(MarkState *self, Moby *owner, Moby *target);

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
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

/* Makes the three axes unit length and square to the forward one. */
static __inline__ void Orthonormalize(MATRIX4 *m)
{
    Normalize(&m->forward);
    Cross(&m->right, &m->up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

Moby *HoloMonocleMark_Spawn__FPC16MonocleEnemyInfoP4Moby(const struct MonocleEnemyInfo *info, Moby *target)
{
    Moby *mark = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xD80345C9, 0xD80345C9, &target->matrix, 0);

    if (mark != 0) {
        MarkState *state = mark->state;

        Orthonormalize(&mark->matrix);
        Spawn__21HoloMonocleMarkEffectP4MobyT1(state, mark, target);
        state->target = target;
        state->info = info;
    }
    return mark;
}
