/* JackHat_Launch__FP4MobyPC4VEC3T0ff15JackHatThrowDiri -- 600 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws a hat from a point at a target, straight or curving in from one side, faster
 * when the target is near. Returns the hat, or 0 when none could be created.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC2 { float x, y; } VEC2;

typedef struct Cubic { float a, b, c, d; } Cubic;
typedef struct Cubic3D { Cubic x, y, z; } Cubic3D;

/* What a thrown hat keeps. */
typedef struct JackHat {
    Cubic3D path;               /* 0x00 */
    VEC2 endStep;               /* 0x30 */
    char ribbon[0x1C];          /* 0x38 */
    struct Moby *target;        /* 0x54 */
    struct Moby *owner;         /* 0x58 */
    float height;               /* 0x5C */
    float field_60;             /* 0x60 */
    float speed;                /* 0x64 */
    float timeScale;            /* 0x68 */
    float field_6C;             /* 0x6C */
    int leadTime;               /* 0x70 */
    int sound;                  /* 0x74 */
    VEC3 axis;                  /* 0x78 */
    float rotation[4];          /* 0x84 */
    int life;                   /* 0x94 */
} JackHat;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x04];
    struct MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0x0D];
    void *params;               /* 0x54 */
    JackHat *state;             /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

typedef struct MATRIX4 { float m[4][4]; } MATRIX4;
typedef struct SOUND_ASSET_HANDLE { unsigned int word_00, word_04; } SOUND_ASSET_HANDLE;

extern const MATRIX4 g_identityMatrix;
extern SOUND_ASSET_HANDLE D_L11_003C92C8;
extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned type, unsigned id, const MATRIX4 *m, int n);
extern void JackHat_GetTargetPos__FP4MobyP4VEC3(Moby *moby, VEC3 *out);
extern void JackHat_CalcPath__FP4MobyPC4VEC3PC4VEC2T1T2(Moby *moby, const VEC3 *start, const VEC2 *startDir, const VEC3 *end, const VEC2 *endDir);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol, float pitch, int b, float dist, unsigned char c, int d);

static __inline__ void Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }
static __inline__ float Length2(const VEC2 *v) { return sqrtf(v->x * v->x + v->y * v->y); }
static __inline__ void Set2(VEC2 *out, float x, float y) { out->x = x; out->y = y; }
static __inline__ void Scale2(VEC2 *out, const VEC2 *v, float s) { out->x = s * v->x; out->y = s * v->y; }
static __inline__ const float *Min(const float *a, const float *b) { return *a < *b ? a : b; }

Moby *JackHat_Launch__FP4MobyPC4VEC3T0ff15JackHatThrowDiri(Moby *owner, const VEC3 *start, Moby *target, float height, float speed, int side, int leadTime)
{
    Moby *moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x11B8E6F4, 0x11B8E6F4, &g_identityMatrix, 0);
    JackHat *hat;
    VEC2 dir, endDir;
    VEC3 end;
    float distance;

    if (moby == 0)
        return 0;
    hat = moby->state;
    hat->owner = owner;
    hat->height = height;
    hat->target = target;
    hat->speed = speed;
    hat->leadTime = leadTime;
    JackHat_GetTargetPos__FP4MobyP4VEC3(moby, &end);
    Set2(&dir, end.x - start->x, end.z - start->z);
    distance = Length2(&dir);
    Scale2(&dir, &dir, 1.0f / distance);
    if (side == 0)
        Set2(&dir, -dir.y, dir.x);
    else if (side == 2)
        Set2(&dir, dir.y, -dir.x);
    Set2(&endDir, dir.x, dir.y);
    JackHat_CalcPath__FP4MobyPC4VEC3PC4VEC2T1T2(moby, start, &dir, &end, &endDir);
    Copy(&moby->pos, start);
    moby->timer = 0.0f;
    if (distance < 15.0f) {
        float scale = 15.0f / distance;
        float limit = 2.5f;

        hat->timeScale = *Min(&scale, &limit);
    } else {
        hat->timeScale = 1.0f;
    }
    hat->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L11_003C92C8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    return moby;
}
