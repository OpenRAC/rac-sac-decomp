/* Lvl08Thorns_Spawn__FPC4VEC3T0 -- 1252 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates a thorn at a point of the ground, turned at random around the ground
 * normal and with a random size, together with the tie that shows it. Returns
 * the thorn, or null.
 */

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

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct ThornState {
    struct Moby *tie;               /* 0x00 */
    float height;                   /* 0x04 */
    float speed;                    /* 0x08 */
    float size;                     /* 0x0C */
} ThornState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    ThornState *state;              /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct MobyType MobyType;

extern MobyType *D_L23_0020C748;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern MobyType *GenericTieForm_GetType__Fv(void);
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const MobyType *type, unsigned int uid, const MATRIX4 *mtx, unsigned int flags, void *data);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float f0, float f1, int flag, float f2, float f3, float f4);

static __inline__ float RandomFloat(void)
{
    return rand() * 4.65661287e-10f;
}

/* A value between base and base + amount. */
static __inline__ float RandomAround(float base, float amount)
{
    return rand() * 4.65661287e-10f * amount + base;
}

static __inline__ void SetVector(VEC4 *out, const VEC3 *in)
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

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

/* Scales a vector to unit length unless it is almost zero. */
static __inline__ void Normalize(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (lengthSq < 9.53674316e-07f)
        return;
    Scale(v, 1.0f / sqrtf(lengthSq));
}

static __inline__ void ScaleAxes(MATRIX4 *m, float scale)
{
    Scale(&m->right, scale);
    Scale(&m->up, scale);
    Scale(&m->forward, scale);
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

Moby *Lvl08Thorns_Spawn__FPC4VEC3T0(const VEC3 *position, const VEC3 *normal)
{
    MATRIX4 matrix;
    Moby *thorn;
    Moby *tie;
    ThornState *state;
    float angle;

    SetVector(&matrix.pos, position);
    SetVector(&matrix.up, normal);
    matrix.right.w = 0.0f;
    matrix.up.w = 0.0f;
    matrix.forward.w = 0.0f;
    matrix.pos.w = 1.0f;
    angle = RandomFloat() * 2.0f * 3.14159274f;
    matrix.right.x = cosf(angle);
    matrix.right.z = sinf(angle);
    matrix.right.y = 0.0f;
    Cross(&matrix.forward, &matrix.right, &matrix.up);
    Normalize(&matrix.forward);
    Cross(&matrix.right, &matrix.up, &matrix.forward);
    Normalize(&matrix.right);

    thorn = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L23_0020C748, 0xEA730D89, &matrix, 0xFF, 0);
    if (thorn == 0)
        return 0;

    state = thorn->state;
    state->size = RandomFloat() * (1.3f - 0.7f) + 0.7f;
    ScaleAxes(&thorn->matrix, state->size);
    ScaleAxes(&matrix, 0.11f);
    tie = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(GenericTieForm_GetType__Fv(), 0x63DACBB9, &matrix, 0xFF, 0);
    if (tie == 0) {
        MOBY_DestroyMoby__FP4MobybN21(thorn, 1, 1, 1);
        return 0;
    }

    state->tie = tie;
    thorn->mode = 0;
    AddScaled(&thorn->matrix.pos, &thorn->matrix.up, -2.5f);
    state->height = 0.11f;
    state->speed = 1.0f / (RandomAround(1.0f, 0.5f) * 25.0f);
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x611FBB6B, 0xE5907021, &thorn->matrix.pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    return thorn;
}
