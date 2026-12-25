/* OperaSandbag_Spawn__FP4VEC3 -- 832 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drops a sandbag, turned in a random direction, from ten units above the
 * floor over the given point, and plays its sound. The result of the sound call
 * is not used.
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

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct MobyType MobyType;
typedef struct Moby Moby;

typedef struct SandbagTypes {
    MobyType *type;                 /* 0x00 */
} SandbagTypes;

extern SandbagTypes D_L18_00214470;
extern SOUND_ASSET_HANDLE D_L18_0034AFF8[2];
extern const VEC3 G_AtVector;
extern const VEC3 G_UpVector;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const MobyType *type, unsigned int uid, const MATRIX4 *mtx, unsigned int flags, void *data);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);

static __inline__ void RandomDirection(VEC4 *out)
{
    float angle;
    float c;
    float s;
    float r;

    out->z = (float)rand() * 9.313226e-10f - 1.0f;
    angle = (float)rand() * 2.9258362e-09f - 3.1415927f;
    c = cosf(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f) {
        s = -s;
    }
    r = sqrtf(1.0f - out->z * out->z);
    out->x = c * r;
    out->y = s * r;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.5367431640625e-07f)) {
        float scale = 1.0f / sqrtf(lengthSq);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

void OperaSandbag_Spawn__FP4VEC3(VEC3 *pos)
{
    MATRIX4 matrix;
    Moby *moby;

    RandomDirection(&matrix.forward);
    if (matrix.forward.y >= 0.9f)
        Cross(&matrix.right, (const VEC3 *)&matrix.forward, &G_AtVector);
    else
        Cross(&matrix.right, &G_UpVector, (const VEC3 *)&matrix.forward);
    Normalize(&matrix.right);
    Cross(&matrix.up, (const VEC3 *)&matrix.forward, (const VEC3 *)&matrix.right);
    matrix.pos.x = pos->x;
    matrix.pos.z = pos->z;
    matrix.pos.y = 10.0f;
    matrix.right.w = 0.0f;
    matrix.up.w = 0.0f;
    matrix.forward.w = 0.0f;
    matrix.pos.w = 1.0f;
    moby = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L18_00214470.type, 0xD7D4A4D5, &matrix, 0xFF, 0);
    if (moby != 0)
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L18_0034AFF8[0], 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
