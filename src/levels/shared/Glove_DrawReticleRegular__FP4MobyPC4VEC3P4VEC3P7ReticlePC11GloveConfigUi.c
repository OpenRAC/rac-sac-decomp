/* Glove_DrawReticleRegular__FP4MobyPC4VEC3P4VEC3P7ReticlePC11GloveConfigUi -- 928 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Follows the arc of a glove throw in up to three rays, then straight down,
 * and hands the first hit to the reticle. Returns 0 when nothing is hit.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;
typedef struct Reticle Reticle;

typedef struct CollSurfaceInfo {
    VEC3 normal;    /* 0x0 */
    char pad_0C[0x4];
    Moby *moby;     /* 0x10 */
    int type;       /* 0x14 */
    char pad_18[0x8];
} CollSurfaceInfo;

typedef struct GloveConfig {
    VEC3 offset;    /* 0x0 */
    float field_0C; /* 0xC */
    float gravity;  /* 0x10 */
    float speed;    /* 0x14 */
} GloveConfig;

extern float sqrtf(float x);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int arg9);

typedef struct MATRIX4 {
    float row[4][4];
} MATRIX4;

struct Moby {
    MATRIX4 matrix; /* 0x0 */
};

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby; /* 0x260 */
} PLAYER;

extern PLAYER *MOBY_GetOwner__FPC4Moby(const Moby *moby);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern int Glove_CollisionCheck__FP4VEC3P15CollSurfaceInfoPC4VEC3N32fPC11GloveConfig(VEC3 *out, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *up, const VEC3 *dir, const VEC3 *start, float time, const GloveConfig *config);
extern int Glove_HandleTargetCollision__FP4MobyPC4VEC3PC15CollSurfaceInfoP4VEC3P7ReticlePC11GloveConfigUi(Moby *moby, const VEC3 *pos, const CollSurfaceInfo *info, VEC3 *target, Reticle *reticle, const GloveConfig *config, unsigned int flags);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* The bool a comparison gives: a single byte. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsZero(float x)
{
    Bool result;

    result.value = __builtin_fabsf(x) <= 0.00001f;
    return result;
}

/* The root (-b - sqrt(b * b - 4ac)) / 2a of a * x * x + b * x + c, or 0 without a real one. */
static __inline__ float SolveQuadratic(float a, float b, float c)
{
    float disc = b * b - a * 4.0f * c;
    float result = 0.0f;

    if (!(disc < 0.0f)) {
        float root = sqrtf(disc);
        float scale = 0.5f / a;

        result = scale * (-b - root);
    }
    return result;
}

int Glove_DrawReticleRegular__FP4MobyPC4VEC3P4VEC3P7ReticlePC11GloveConfigUi(Moby *moby, const VEC3 *dir, VEC3 *target, Reticle *reticle, const GloveConfig *config, unsigned int flags)
{
    VEC3 hit;
    CollSurfaceInfo info;
    VEC3 start;
    VEC3 previous;
    VEC3 down;
    VEC3 pos;
    float distance;
    float rise;
    float time;
    Moby *owner = MOBY_GetOwner__FPC4Moby(moby)->moby;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&start, &owner->matrix, &config->offset);
    rise = Dot(dir, (VEC3 *)owner->matrix.row[1]) * config->speed;
    if (!IsZero(rise).value) {
        if (Glove_CollisionCheck__FP4VEC3P15CollSurfaceInfoPC4VEC3N32fPC11GloveConfig(&hit, &info, &start, (VEC3 *)owner->matrix.row[1], dir, &start, rise / config->gravity, config))
            return Glove_HandleTargetCollision__FP4MobyPC4VEC3PC15CollSurfaceInfoP4VEC3P7ReticlePC11GloveConfigUi(moby, &hit, &info, target, reticle, config, flags);
    } else {
        Copy(&hit, &start);
    }
    Copy(&previous, &hit);
    time = SolveQuadratic(config->gravity * -0.5f, rise, config->offset.y * config->field_0C);
    if (Glove_CollisionCheck__FP4VEC3P15CollSurfaceInfoPC4VEC3N32fPC11GloveConfig(&hit, &info, &previous, (VEC3 *)owner->matrix.row[1], dir, &start, time, config))
        return Glove_HandleTargetCollision__FP4MobyPC4VEC3PC15CollSurfaceInfoP4VEC3P7ReticlePC11GloveConfigUi(moby, &hit, &info, target, reticle, config, flags);
    Copy(&previous, &hit);
    if (Glove_CollisionCheck__FP4VEC3P15CollSurfaceInfoPC4VEC3N32fPC11GloveConfig(&hit, &info, &previous, (VEC3 *)owner->matrix.row[1], dir, &start, time * 2.0f, config))
        return Glove_HandleTargetCollision__FP4MobyPC4VEC3PC15CollSurfaceInfoP4VEC3P7ReticlePC11GloveConfigUi(moby, &hit, &info, target, reticle, config, flags);
    Copy(&previous, &hit);
    Negate(&down, (VEC3 *)owner->matrix.row[1]);
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, &previous, &down, 5.0f, 0x78, 0, 0, 0)) {
        AddScaled(&pos, &previous, &down, distance);
        return Glove_HandleTargetCollision__FP4MobyPC4VEC3PC15CollSurfaceInfoP4VEC3P7ReticlePC11GloveConfigUi(moby, &pos, &info, target, reticle, config, 0);
    }
    return 0;
}
