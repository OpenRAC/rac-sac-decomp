/* Arena4Trash_Spawn__FPC7MATRIX4PC4VEC3 -- 596 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates one of two pieces of trash at a matrix and throws it with a velocity and a
 * random spin.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX4 MATRIX4;
typedef struct BALLPHYSICS_Body BALLPHYSICS_Body;
typedef struct BALLPHYSICS_Dispatcher BALLPHYSICS_Dispatcher;
typedef struct BALLPHYSICS_Config BALLPHYSICS_Config;

typedef struct Moby {
    char pad_00[0x58];
    void *state;                    /* 0x58 */
} Moby;

#define PI 3.14159274f

extern BALLPHYSICS_Dispatcher g_a4Trash_physics;
extern const BALLPHYSICS_Config D_L03_00294A10;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, int n);
extern void BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(
    BALLPHYSICS_Body *body, BALLPHYSICS_Dispatcher *dispatcher, const BALLPHYSICS_Config *config,
    const VEC3 *velocity, const VEC3 *axis, float sine, float cosine);

/* A random number from 0 to n - 1. */
static __inline__ int RandomInt(int n)
{
    return rand() % n;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return rand() * 4.65661287e-10f * range + low;
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

/* A random unit vector. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle, c, s, radius;

    out->z = (float)rand() * 9.31322575e-10f - 1.0f;
    angle = (float)rand() * 2.92583624e-09f - PI;
    c = cosf(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    radius = sqrtf(1.0f - out->z * out->z);
    out->x = c * radius;
    out->y = s * radius;
}

Moby *Arena4Trash_Spawn__FPC7MATRIX4PC4VEC3(const MATRIX4 *matrix, const VEC3 *velocity)
{
    Moby *moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x207B02B7, RandomInt(2) ? 0x01339A1D : 0x70784370, matrix, 0);

    if (moby != 0) {
        BALLPHYSICS_Body *body = moby->state;
        VEC3 axis;
        float angle;
        float cosine;
        float sine;

        RandomDirection(&axis);
        angle = RandomRange(-PI, PI);
        cosine = cosf(angle);
        sine = SineFromCosine(angle, cosine);
        BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(
            body, &g_a4Trash_physics, &D_L03_00294A10, velocity, &axis, sine, cosine);
        return moby;
    }
    return 0;
}
