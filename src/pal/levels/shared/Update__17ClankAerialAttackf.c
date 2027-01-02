/* Update__17ClankAerialAttackf -- 520 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the attack animation when Clank has fallen near the ground, eases the camera height
 * towards its limit, goes to the falling animation when the attack is over and applies gravity.
 */

struct Moby;

/* What the attack remembers from one frame to the next. */
typedef struct AerialAttackData {
    float rockets[6];           /* 0x00: particles due for each boot */
    int sound;                  /* 0x18 */
    float gravity;              /* 0x1C */
    float cameraSpeed;          /* 0x20 */
    float cameraHeight;         /* 0x24 */
    float cameraLimit;          /* 0x28 */
    int phase;                  /* 0x2C */
    unsigned char thrown;       /* 0x30 */
} AerialAttackData;

typedef struct CLANK {
    char pad_0000[0x34];
    float height;               /* 0x0034 */
    char pad_0038[0x78];
    float fallSpeed;            /* 0x00B0 */
    char pad_00B4[0x80];
    float moveSpeed;            /* 0x0134 */
    float moveTarget;           /* 0x0138 */
    char pad_013C[0xED];
    unsigned char groundFound;  /* 0x0229 */
    char pad_022A[0xE];
    float groundDistance;       /* 0x0238 */
    char pad_023C[4];
    float groundHeight;         /* 0x0240 */
    char pad_0244[0x1C];
    struct Moby *moby;          /* 0x0260 */
    char pad_0264[0x158];
    int anim;                   /* 0x03BC */
    char pad_03C0[0x39C];
    float cameraHeight;         /* 0x075C */
    char pad_0760[0xA91];
    unsigned char fallState;    /* 0x11F1 */
} CLANK;

typedef struct StateMachine {
    char pad_00[0xC];
    AerialAttackData *data;     /* 0x0C */
    CLANK *clank;               /* 0x10 */
} StateMachine;

typedef struct ClankAerialAttack {
    char pad_00[4];
    StateMachine *machine;      /* 0x04 */
} ClankAerialAttack;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int checkLoop);
extern void PLAYER_UpdateMovement__FP6PLAYER(CLANK *clank);
extern int CLANK_GetFallState__FP5CLANKf(CLANK *clank, float up);

#define SPRING_RATE (14.0f * (1.0f / 25.0f))
#define SPRING_DECAY 0.62708908f        /* exp(-14 / 30), not adapted to the rate above */

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a < *b ? b : a;
}

/* One frame of a critically damped spring. */
static __inline__ void UpdateSpring(float *value, float *speed, float target)
{
    float delta = *value - target;
    float change = (*speed + delta * SPRING_RATE) * SPRING_DECAY;
    float rest = change + delta * SPRING_DECAY;

    *value = rest + target;
    *speed = change - rest * SPRING_RATE;
}

void Update__17ClankAerialAttackf(ClankAerialAttack *self, float elapsed)
{
    AerialAttackData *data = self->machine->data;
    CLANK *clank = self->machine->clank;

    if (data->phase == 0 && clank->groundDistance <= 0.8f) {
        clank->fallSpeed = 0.0f;
        clank->anim = 0xA3;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(clank->moby, 0xA3, 0.15f, 0, 1, clank->fallSpeed);
        data->phase = 1;
        data->gravity = 2.0f * (0.8f - 0.6f) / (18.0f * 18.0f);
        clank->height += 0.8f - clank->groundDistance;
    }
    if (clank->groundFound) {
        float limit = clank->groundHeight - clank->height + 0.4f;

        limit = *Max(&data->cameraLimit, &limit);
        UpdateSpring(&data->cameraHeight, &data->cameraSpeed, limit);
        if (data->cameraHeight < limit)
            data->cameraHeight = limit;
        clank->cameraHeight = data->cameraHeight;
    }
    if (clank->anim == 0xA3 && MOBY_CheckMobyAnimDone__FPC4Mobyb(clank->moby, 1)) {
        clank->anim = 0xB;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(clank->moby, 0xB, 0.15f, 0, 1, 0.0f);
    }
    clank->moveTarget = 0.0f;
    clank->moveSpeed = 0.0f;
    PLAYER_UpdateMovement__FP6PLAYER(clank);
    clank->fallSpeed -= data->gravity;
    if (clank->fallSpeed < -0.23f)
        clank->fallSpeed = -0.23f;
    clank->fallState = CLANK_GetFallState__FP5CLANKf(clank, 0.0f);
}
