/* TreehousePlasmaBall_Update__FP4Mobyf -- 612 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the player is inside the ball's trigger, emits up to three wisps in random
 * directions and draws the sphere around them.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Player;

typedef struct {
    char pad_00[0x14];
    float frameCount;               /* 0x14 */
    char pad_18[0x18];
    float frameWidth;               /* 0x30 */
} WispConfig;

typedef struct {
    float life;                     /* 0x00 */
    VEC3 direction;                 /* 0x04 */
    float left;                     /* 0x10 */
    float right;                    /* 0x14 */
    float *radius;                  /* 0x18 */
    VEC3 *center;                   /* 0x1C */
    WispConfig *config;             /* 0x20 */
} Wisp;

typedef struct {
    char group[0x14];               /* 0x00 */
    float radius;                   /* 0x14 */
} State;

typedef struct {
    void *trigger;                  /* 0x00 */
} Params;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    Params *params;                 /* 0x54 */
    State *state;                   /* 0x58 */
} Moby;

extern Player *g_pActivePlayer;
extern WispConfig D_L31_002496E0;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern Wisp *PAR_Emit__FPiP9PAR_Groupi(int *count, void *group, int wanted);
extern void TreehousePlasmaBall_DrawSphere__FPC4VEC3ff(const VEC3 *pos, float height, float width);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ int RandomIndex(int count)
{
    return count != 0 ? rand() % count : 0;
}

static __inline__ float SquareRoot(float x)
{
    return sqrtf(x);
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    *cosine = cosf(angle);
    *sine = SquareRoot(1.0f - *cosine * *cosine);
    if (angle < 0.0f)
        *sine = -*sine;
}

static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float sine;
    float cosine;
    float across;

    out->z = rand() * 9.31322575e-10f - 1.0f;
    angle = rand() * 2.92583624e-09f - 3.14159274f;
    SinCos(angle, &sine, &cosine);
    across = SquareRoot(1.0f - out->z * out->z);
    out->x = cosine * across;
    out->y = sine * across;
}

static __inline__ void Attach(Wisp *wisp, VEC3 *center, float *radius, WispConfig *config)
{
    wisp->center = center;
    wisp->radius = radius;
    wisp->config = config;
}

void TreehousePlasmaBall_Update__FP4Mobyf(Moby *moby, float dt)
{
    State *state = moby->state;

    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(moby->params->trigger, &g_pActivePlayer->pos)) {
        WispConfig *config = &D_L31_002496E0;
        unsigned int i;

        for (i = 0; i < 3; i++) {
            int count;
            Wisp *wisp = PAR_Emit__FPiP9PAR_Groupi(&count, state, 1);

            if (count != 0) {
                int frame;

                RandomDirection(&wisp->direction);
                Attach(wisp, &moby->pos, &state->radius, config);
                frame = RandomIndex((int)config->frameCount);
                wisp->left = config->frameWidth * frame;
                wisp->right = wisp->left + config->frameWidth;
                wisp->life = 1.0f;
            }
        }
        TreehousePlasmaBall_DrawSphere__FPC4VEC3ff(&moby->pos, state->radius, state->radius);
    }
}
