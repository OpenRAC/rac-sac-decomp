/* HenchbotDynamite_Spawn__FP4Mobyf -- 1152 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Throws five sticks of dynamite from the given object in random directions, with
 * random fuse times, towards a floor of the given height.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct DynamiteState {
    char pad_00[0x3C];
    VEC3 fuseScale;         /* 0x3C */
    char pad_48[4];
    VEC3 velocity;          /* 0x4C */
    float gravity;          /* 0x58 */
    float floorHeight;      /* 0x5C */
    float invFuseTime;      /* 0x60 */
    unsigned char mode;     /* 0x64 */
    int sound;              /* 0x68 */
} DynamiteState;

struct Moby;

typedef int (*HitFn)(struct Moby *moby, float damage, int a, int b, const VEC3 *source, const VEC4 *direction, struct Moby *attacker);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;              /* 0x20 */
} MobyType;

typedef struct Moby {
    VEC4 right;             /* 0x00 */
    VEC4 up;                /* 0x10 */
    VEC4 forward;           /* 0x20 */
    VEC4 pos;               /* 0x30 */
    MobyType *type;         /* 0x40 */
    char pad_44[0x14];
    DynamiteState *state;   /* 0x58 */
    char pad_5C[0x14];
    float fuseTime;         /* 0x70 */
} Moby;

extern const VEC3 G_UpVector;
extern const SOUND_ASSET_HANDLE D_L11_003C6210[2];

extern int rand(void);
extern float sqrtf(float x);
extern void MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(VEC3 *out, const VEC3 *axis, float cosine, float turn);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const Moby *matrix, unsigned char form);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int a, float range, unsigned char b, int c);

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

static __inline__ float RandomRange(float low, float high)
{
    return rand() * ((high - low) * (1.0f / 2147483648.0f)) + low;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

void HenchbotDynamite_Spawn__FP4Mobyf(Moby *moby, float floorHeight)
{
    float previous = rand();
    unsigned int i;

    for (i = 0; i < 5; i++) {
        float random = rand();
        float turn = rand();
        VEC3 direction;
        VEC3 velocity;
        Moby *dynamite;
        float cosine = previous * (0.55f * (1.0f / 2147483648.0f)) + 0.45f;
        float angle = turn * (6.2831855f * (1.0f / 2147483648.0f)) + -3.1415927f;
        float speed = random * ((0.2f - 0.15f) * (1.0f / 2147483648.0f)) + 0.15f;

        previous = turn;
        MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(&direction, (VEC3 *)&moby->up, cosine, angle);
        Scale(&velocity, &direction, speed);
        dynamite = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xBF84F403, 0xBF84F403, moby, 0);
        if (dynamite != 0) {
            DynamiteState *state = dynamite->state;

            CopyVector(&state->velocity, &velocity);
            state->floorHeight = floorHeight + 0.2f;
            state->gravity = 9.8f * (1.0f / 25.0f) * (1.0f / 25.0f);
            CopyVector((VEC3 *)&dynamite->forward, &velocity);
            dynamite->forward.y = 0.0f;
            if (!SafeNormalize((VEC3 *)&dynamite->forward, (VEC3 *)&dynamite->forward)) {
                CopyVector((VEC3 *)&dynamite->forward, (VEC3 *)&moby->forward);
            } else {
                Cross((VEC3 *)&dynamite->right, &G_UpVector, (VEC3 *)&dynamite->forward);
                dynamite->right.w = 0.0f;
                Normalize((VEC3 *)&dynamite->right);
                Cross((VEC3 *)&dynamite->up, (VEC3 *)&dynamite->forward, (VEC3 *)&dynamite->right);
                dynamite->up.w = 0.0f;
            }
            dynamite->pos.y += 0.5f;
            dynamite->fuseTime = RandomRange(2.5f, 3.5f);
            state->invFuseTime = 1.0f / dynamite->fuseTime;
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(dynamite, &D_L11_003C6210[0], 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
    }
}
