/* HenchbotGangMember_Spawn__FPC4VEC3 -- 752 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a gang member at the given point, facing the player, if there is ground
 * of the right kind below it. The fourth component of the right axis is cleared
 * twice, once with the axis and once with the whole matrix.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;             /* 0x00 */
    VEC4 up;                /* 0x10 */
    VEC4 forward;           /* 0x20 */
    VEC4 pos;               /* 0x30 */
} MATRIX4;

typedef struct CollSurfaceInfo {
    VEC3 normal;            /* 0x00 */
    int unk_0C;
    struct Moby *moby;      /* 0x10 */
    int type;               /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct PLAYER {
    MATRIX4 matrix;         /* 0x00 */
} PLAYER;

extern const VEC3 G_UpVector;
extern const float D_L10_002D9CC4;          /* depth searched for ground */
extern PLAYER *g_pActivePlayer;

extern float sqrtf(float x);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *height, CollSurfaceInfo *info, const VEC3 *start, float end, int a, int b);
extern struct Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, unsigned char form);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.5367431640625e-07f)) {
        float scale = 1.0f / sqrtf(lengthSq);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ unsigned char SafeNormalize(VEC3 *out, const VEC3 *in)
{
    float lengthSq = in->x * in->x + in->y * in->y + in->z * in->z;
    float scale;

    if (lengthSq < 9.5367431640625e-07f) {
        return 0;
    }
    scale = 1.0f / sqrtf(lengthSq);
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
    return 1;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void HenchbotGangMember_Spawn__FPC4VEC3(const VEC3 *position)
{
    VEC3 start;
    CollSurfaceInfo info;
    MATRIX4 matrix;
    float height;
    unsigned char hit;

    AddScaled(&start, position, &G_UpVector, 2.0f);
    hit = MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&height, &info, &start, start.y - D_L10_002D9CC4, 0x38, 0);
    if (hit && info.type == 1) {
        Subtract((VEC3 *)&matrix.forward, (VEC3 *)&g_pActivePlayer->matrix.pos, position);
        matrix.forward.y = 0.0f;
        if (SafeNormalize((VEC3 *)&matrix.forward, (VEC3 *)&matrix.forward)) {
            Cross((VEC3 *)&matrix.right, &G_UpVector, (VEC3 *)&matrix.forward);
            matrix.right.w = 0.0f;
            Normalize((VEC3 *)&matrix.right);
            Cross((VEC3 *)&matrix.up, (VEC3 *)&matrix.forward, (VEC3 *)&matrix.right);
            CopyVector((VEC3 *)&matrix.pos, &start);
            SetAffine(&matrix);
            MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xAA1ECEE4, 0xAA1ECEE4, &matrix, 0);
        }
    }
}
