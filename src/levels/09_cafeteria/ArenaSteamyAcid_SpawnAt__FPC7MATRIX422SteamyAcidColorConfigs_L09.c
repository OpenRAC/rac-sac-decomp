/* ArenaSteamyAcid_SpawnAt__FPC7MATRIX422SteamyAcidColorConfigs -- 480 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a pour of steamy acid at a matrix, stands it upright facing the world's forward
 * axis and gives it the wanted colour; colour 3 keeps the random one.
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

typedef struct SteamyAcidState {
    int pourTime;                   /* 0x00 */
    int lifeTime;                   /* 0x04 */
    int splashTime;                 /* 0x08 */
    int delay;                      /* 0x0C */
    VEC3 pos;                       /* 0x10 */
    float scroll[3];                /* 0x1C */
    int unk_28;                     /* 0x28 */
    int unk_2C;                     /* 0x2C */
    int colorConfig;                /* 0x30 */
    float unk_34;                   /* 0x34 */
    unsigned int sound;             /* 0x38 */
} SteamyAcidState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x7];
    unsigned char color;            /* 0x47 */
    char pad_48[0x10];
    SteamyAcidState *state;         /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x8];
    float lifeTime;                 /* 0x70 */
    char pad_74[0xC];
} Moby;

struct MobyType;

typedef struct MobyTypeRef {
    struct MobyType *type;
} MobyTypeRef;

extern MobyTypeRef D_L09_00293398;
extern const VEC3 G_AtVector;
extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const struct MobyType *type, unsigned int uid, const MATRIX4 *matrix, unsigned int flags, void *data);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Completes an upright matrix around its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, (const VEC3 *)&m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, (const VEC3 *)&m->right);
    m->up.w = 0.0f;
}

static __inline__ int IsColorChosen(int colorConfig)
{
    return colorConfig != 3;
}

Moby *ArenaSteamyAcid_SpawnAt__FPC7MATRIX422SteamyAcidColorConfigs(const MATRIX4 *matrix, int colorConfig)
{
    Moby *moby = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L09_00293398.type, 0x75A77A42, matrix, 0xFF, 0);
    SteamyAcidState *state;

    if (moby == 0) {
        return 0;
    }
    Copy((VEC3 *)&moby->matrix.forward, &G_AtVector);
    BuildBasis(&moby->matrix, &G_UpVector);
    state = moby->state;
    if (IsColorChosen(colorConfig)) {
        state->colorConfig = colorConfig;
    }
    return moby;
}
