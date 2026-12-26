/* ShardGunShell_Spawn__FP4MobyPC4VEC3P7MATRIX4 -- 708 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws an empty shell out of the shard gun: creates the shell at the given place,
 * gives it a random spin axis and a random speed along the right side of the gun.
 *
 * Without effect: the cosine of the start angle begins as its sign, which is 1, and is multiplied
 * by its size, so the compiler removes the multiplication. The retail code shows it only by moving
 * the cosine into the register that held the 1.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct BALLPHYSICS_Body BALLPHYSICS_Body;
typedef struct BALLPHYSICS_Dispatcher BALLPHYSICS_Dispatcher;
typedef struct BALLPHYSICS_Config BALLPHYSICS_Config;

typedef struct ShellState {
    char body[0x3C];                /* 0x00 */
    float dustCount;                /* 0x3C */
} ShellState;

typedef struct Moby {
    char pad_00[0x58];
    ShellState *state;              /* 0x58 */
} Moby;

extern BALLPHYSICS_Dispatcher g_shardgunShell_physics;
extern const BALLPHYSICS_Config D_L03_002963A0;
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int id, unsigned int uid, const MATRIX4 *matrix, unsigned char flags);

extern void BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(
    BALLPHYSICS_Body *body, BALLPHYSICS_Dispatcher *dispatcher, const BALLPHYSICS_Config *config,
    const VEC3 *velocity, const VEC3 *axis, float sine, float cosine);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return rand() * 4.65661287e-10f * range + low;
}

static __inline__ void Scale(VEC3 *out, const VEC4 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

/* The sine and cosine of an angle from -pi to pi. Both start as a sign, then get their size. */
static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float value;

    *cosine = 1.0f;
    *sine = angle < 0.0f ? -1.0f : 1.0f;
    value = cosf(angle);
    *sine *= Sqrt(1.0f - value * value);
    *cosine *= value;
}

/* A random unit vector. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle, c, s, radius;

    out->z = (float)rand() * 9.31322575e-10f - 1.0f;
    angle = (float)rand() * 2.92583624e-09f - 3.14159274f;
    c = cosf(angle);
    s = Sqrt(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    radius = Sqrt(1.0f - out->z * out->z);
    out->x = c * radius;
    out->y = s * radius;
}

Moby *ShardGunShell_Spawn__FP4MobyPC4VEC3P7MATRIX4(Moby *gun, const VEC3 *pos, const MATRIX4 *axes)
{
    MATRIX4 matrix;
    Moby *moby;

    matrix.forward.x = axes->forward.x;
    matrix.forward.y = axes->forward.y;
    matrix.forward.z = axes->forward.z;
    matrix.right.x = axes->right.x;
    matrix.right.y = axes->right.y;
    matrix.right.z = axes->right.z;
    matrix.up.x = axes->up.x;
    matrix.up.y = axes->up.y;
    matrix.up.z = axes->up.z;
    matrix.pos.x = pos->x;
    matrix.pos.y = pos->y;
    matrix.pos.z = pos->z;
    matrix.right.w = 0.0f;
    matrix.up.w = 0.0f;
    matrix.forward.w = 0.0f;
    matrix.pos.w = 1.0f;
    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xB701FFCA, 0xB701FFCA, &matrix, 0);
    if (moby != 0) {
        ShellState *state = moby->state;
        VEC3 axis;
        VEC3 velocity;
        float cosine;
        float sine;

        RandomDirection(&axis);
        SinCos(0.3f, &sine, &cosine);
        Scale(&velocity, &axes->right, RandomRange(0.2f, 0.25f));
        BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(
            (BALLPHYSICS_Body *)state, &g_shardgunShell_physics, &D_L03_002963A0, &velocity, &axis, sine, cosine);
        state->dustCount = 0.0f;
    }
    return moby;
}
