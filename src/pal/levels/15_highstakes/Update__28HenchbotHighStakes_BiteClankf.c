/* Update__28HenchbotHighStakes_BiteClankf -- 1264 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the attack on Clank: the henchbot turns towards him, strikes and damages him,
 * waits for a random time and strikes again; sparks fly 0.6 seconds into an animation.
 * The height set halfway between the two is replaced by the height of the henchbot.
 * The height difference of the direction is also worked out first and then overwritten
 * with zero.
 */

extern float sqrtf(float x);
extern float fabsf(float x);
extern int rand(void);

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;

typedef struct HenchbotParams {
    char pad_00[0x4C];
    Moby *clank;                    /* 0x4C */
} HenchbotParams;

struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 position;                  /* 0x30 */
    char pad_40[0x14];
    HenchbotParams *params;         /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
};

typedef struct BiteClankData {
    int phase;                      /* 0x00 */
    float turnAngle;                /* 0x04 */
    float turnSpeed;                /* 0x08 */
} BiteClankData;

typedef struct StateMachine {
    char pad_00[0xC];
    BiteClankData *data;            /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct SpringParams {
    float field_00[3];
} SpringParams;

typedef struct TurnConfig {
    char pad_00[0xC];
    SpringParams spring;            /* 0x0C */
} TurnConfig;

typedef struct BiteClankConfig {
    TurnConfig *turn;               /* 0x00 */
} BiteClankConfig;

typedef struct HenchbotHighStakes_BiteClank {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[4];
    BiteClankConfig *config;        /* 0x0C */
} HenchbotHighStakes_BiteClank;

extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(Moby *matrix, float *angle,
                                                                       float *speed,
                                                                       const VEC4 *direction,
                                                                       const SpringParams *spring);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);
extern void HighStakesGBClank_Damage__FP4MobyUif(Moby *clank, unsigned int damage, float strength);
extern void HighStakesGB_FocusCamClankOnce__FP4VEC3(VEC4 *position);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC4 *position);

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Add(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(VEC4 *out, const VEC4 *a, float scale)
{
    out->x = a->x * scale;
    out->y = a->y * scale;
    out->z = a->z * scale;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSquared = Dot(v, v);

    if (!(lengthSquared < 9.5367431640625e-07f)) {
        float scale = 1.0f / sqrtf(lengthSquared);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ int IsNear(float a, float b)
{
    return fabsf(a - b) <= 0.00001f;
}

/* The strike lands 0.6 seconds into the animation. */
static __inline__ int IsStriking(const Moby *moby)
{
    unsigned char striking = IsNear(MOBY_GetMobyAnimTime__FPC4Moby(moby), 15.0f * (1.0f / 25.0f));

    return striking;
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return rand() * (1.0f / 2147483648.0f) * range + min;
}

static __inline__ void EmitSparks(Moby *moby, Moby *clank)
{
    VEC4 middle;

    Subtract(&middle, &clank->position, &moby->position);
    Scale(&middle, &middle, 0.5f);
    Add(&middle, &middle, &moby->position);
    middle.y = moby->position.y;
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0xF, &middle);
}

void Update__28HenchbotHighStakes_BiteClankf(HenchbotHighStakes_BiteClank *self, float dt)
{
    Moby *moby = self->machine->moby;
    BiteClankData *data = self->machine->data;
    HenchbotParams *params = moby->params;

    moby->timer -= 1.0f;
    switch (data->phase) {
    case 0: {
        VEC4 direction;

        Subtract(&direction, &params->clank->position, &moby->position);
        direction.y = 0.0f;
        Normalize(&direction);
        GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(moby, &data->turnAngle,
                                                                   &data->turnSpeed, &direction,
                                                                   &self->config->turn->spring);
        if (direction.x * moby->forward.x + direction.z * moby->forward.z >= 0.98f)
            data->phase = 1;
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 1, 0.125f, 0, 1, 0.0f);
        break;
    }
    case 1:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 8, 0.125f, 0, 1, 0.0f);
            data->phase = 2;
        }
        HighStakesGB_FocusCamClankOnce__FP4VEC3(&moby->position);
        break;
    case 2:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            HighStakesGBClank_Damage__FP4MobyUif(params->clank, 0xF, 3.0f);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 8, 0.125f, 0, 1, 0.0f);
            data->phase = 3;
            moby->timer = RandomRange(75.0f, 100.0f);
        } else if (IsStriking(moby)) {
            EmitSparks(moby, params->clank);
        }
        HighStakesGB_FocusCamClankOnce__FP4VEC3(&moby->position);
        break;
    case 3:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1) && moby->timer < 0.0f) {
            data->phase = 1;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
        } else if (IsStriking(moby)) {
            EmitSparks(moby, params->clank);
        }
        HighStakesGB_FocusCamClankOnce__FP4VEC3(&moby->position);
        break;
    }
}
