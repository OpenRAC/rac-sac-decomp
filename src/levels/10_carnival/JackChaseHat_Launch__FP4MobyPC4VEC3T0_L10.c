/* JackChaseHat_Launch__FP4MobyPC4VEC3T0 -- 796 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a hat at a point, turned towards the target it is thrown at, and starts its
 * flying sound.  Returns the hat, or 0 when none could be created.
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

struct Moby;

/* The first member is the ribbon group that trails behind the hat. */
typedef struct RIBBON_LinearGroup {
    int data[7];
} RIBBON_LinearGroup;

typedef struct HatState {
    RIBBON_LinearGroup trail;       /* 0x00 */
    struct Moby *target;            /* 0x1C */
    struct Moby *owner;             /* 0x20 */
    VEC3 dir;                       /* 0x24 */
    float field_30;                 /* 0x30 */
    float distance;                 /* 0x34 */
    float speed;                    /* 0x38 */
    int sound;                      /* 0x3C */
} HatState;

typedef struct Moby {
    VEC4 left;                      /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    struct MobyType *type;      /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    HatState *state;            /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

extern const MATRIX4 g_identityMatrix;
extern const VEC3 G_UpVector;
extern SOUND_ASSET_HANDLE D_L10_003B1CB0;
extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id,
                                                const MATRIX4 *matrix, int n);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, Moby *matrix, float x, float y,
                                                              float z);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby,
                                                                 const SOUND_ASSET_HANDLE *sound,
                                                                 float volume, float pitch, int a,
                                                                 float b, unsigned char c, int d);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SubVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Scales a vector to unit length and returns the length it had. */
static __inline__ float NormalizeFast(VEC3 *v)
{
    float length = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    float scale = 1.0f / length;

    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
    return length;
}

/* Does the same but leaves a nearly zero vector alone and returns 0 for it. */
static __inline__ float Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSq < 9.5367431640625e-07f)
        return 0.0f;
    length = sqrtf(lengthSq);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* Builds the three axes of a moby from its forward and an up direction. */
static __inline__ void LookAt(Moby *moby, const VEC3 *forward, const VEC3 *up)
{
    CopyVec3((VEC3 *)&moby->forward, forward);
    Cross(&moby->left, up, (VEC3 *)&moby->forward);
    moby->left.w = 0.0f;
    Normalize((VEC3 *)&moby->left);
    Cross(&moby->up, (VEC3 *)&moby->forward, (VEC3 *)&moby->left);
    moby->up.w = 0.0f;
}

Moby *JackChaseHat_Launch__FP4MobyPC4VEC3T0(Moby *self, const VEC3 *from, Moby *target)
{
    Moby *hat = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xA36B73B4, 0xA36B73B4, &g_identityMatrix, 0);

    if (hat != 0) {
        HatState *state = hat->state;

        state->target = target;
        state->owner = self;
        state->speed = 0.07f;
        SubVec3(&state->dir, (VEC3 *)&target->pos, from);
        state->distance = NormalizeFast(&state->dir);
        LookAt(hat, &state->dir, &G_UpVector);
        MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, hat, 3.0f, 3.0f, 3.0f);
        CopyVec3((VEC3 *)&hat->pos, from);
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
            hat, &D_L10_003B1CB0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
    return hat;
}
