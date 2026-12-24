/* PorkBomb_Fire__FP4MobyPC4VEC3Uiff -- 532 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws a pork bomb: sets its level and range and starts it as a ball that rolls
 * around a random axis.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct BALLPHYSICS_Config {
    float gravity;                  /* 0x00 */
    float spinDamping;              /* 0x04 */
} BALLPHYSICS_Config;

typedef struct BALLPHYSICS_Body {
    char pad_00[0x38];
} BALLPHYSICS_Body;

typedef struct PorkBombState {
    char pad_00[0x8];
    BALLPHYSICS_Body body;          /* 0x08 */
    float scale;                    /* 0x40 */
    float range;                    /* 0x44 */
    float distance;                 /* 0x48 */
    float speed;                    /* 0x4C */
    unsigned int level;             /* 0x50 */
} PorkBombState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x58 - 0x46];
    PorkBombState *state;           /* 0x58 */
} Moby;

struct BALLPHYSICS_Dispatcher;

extern char g_porkBomb_physics[];
extern const BALLPHYSICS_Config D_L03_003DA788;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(BALLPHYSICS_Body *body, struct BALLPHYSICS_Dispatcher *dispatcher, const BALLPHYSICS_Config *config, const VEC3 *velocity, const VEC3 *spinAxis, float spinSin, float spinCos);

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

/* The sine of an angle of [-pi, pi] whose cosine is known. */
static __inline__ float SinFromCos(float angle, float c)
{
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    return s;
}

/* The sine and cosine of an angle; the sine takes the angle's sign. */
static __inline__ void SinCos(float angle, float *s, float *c)
{
    *s = angle < 0.0f ? -1.0f : 1.0f;
    *c = cosf(angle);
    *s *= sqrtf(1.0f - *c * *c);
}

/* A random unit vector. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float c;
    float s;
    float radius;

    out->z = rand() * 9.31322575e-10f - 1.0f;
    angle = rand() * 2.92583624e-09f - 3.14159274f;
    c = cosf(angle);
    s = SinFromCos(angle, c);
    radius = sqrtf(1.0f - out->z * out->z);
    out->x = c * radius;
    out->y = s * radius;
}

void PorkBomb_Fire__FP4MobyPC4VEC3Uiff(Moby *self, const VEC3 *direction, unsigned int level, float speed, float range)
{
    PorkBombState *state = self->state;
    VEC3 axis;
    VEC3 velocity;
    float s;
    float c;

    if (range < 5.0f) {
        state->range = range;
    }
    state->speed = speed;
    state->level = level;
    RandomDirection(&axis);
    SinCos(0.1f, &s, &c);
    Scale(&velocity, direction, speed);
    BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(&state->body, (struct BALLPHYSICS_Dispatcher *)g_porkBomb_physics, &D_L03_003DA788, &velocity, &axis, s, c);
    self->mode = 1;
}
