/* OperaPowerup_Init__FP4Moby -- 404 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the energy powerup of the opera: random phases for its bobbing and its turning, full size,
 * thirty seconds to live and two flares.
 *
 * Note: the position of the powerup is written back onto itself, which leaves no instruction. Its
 * traces are the order of the two saved registers (the moby is used eight times more than the
 * visible instructions do) and the register of the thirty seconds, which stands behind four others
 * that nothing visible uses.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct FLARE_Cluster {
    char data[0x30];
} FLARE_Cluster;

typedef struct FLARE_ClusterConfig FLARE_ClusterConfig;

/* What the powerup keeps for itself. */
typedef struct PowerupState {
    FLARE_Cluster flares;           /* 0x00 */
    VEC2 bob;                       /* 0x30 */
    VEC2 turn;                      /* 0x38 */
    float scale;                    /* 0x40 */
} PowerupState;

/* Only the members used here. */
typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    PowerupState *state;            /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

extern const FLARE_ClusterConfig D_L18_0034CFA8;
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

extern void FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(FLARE_Cluster *cluster,
    const FLARE_ClusterConfig *config, int count);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

/* Gives a random number between zero and one. */
static __inline__ float RandomFloat(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

/* Gives a random angle between minus pi and pi. */
static __inline__ float RandomAngle(void)
{
    return RandomFloat() * 6.2831855f + -3.1415927f;
}

/* Finds the sine that belongs to a known cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);

    *sine = SineOf(angle, c);
    *cosine = c;
}

static __inline__ void SetPhase(VEC2 *phase, float angle)
{
    SinCos(angle, &phase->x, &phase->y);
}

static __inline__ void SetPosition(Moby *self, float x, float y, float z, float w)
{
    self->pos.x = x;
    self->pos.y = y;
    self->pos.z = z;
    self->pos.w = w;
}

int OperaPowerup_Init__FP4Moby(Moby *self)
{
    PowerupState *state = self->state;

    SetPhase(&state->bob, RandomAngle());
    SetPhase(&state->turn, RandomAngle());
    SetPosition(self, self->pos.x, self->pos.y, self->pos.z, self->pos.w);
    state->scale = 1.0f;
    self->timer = 30.0f;
    FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(&state->flares, &D_L18_0034CFA8, 2);
    return 1;
}
