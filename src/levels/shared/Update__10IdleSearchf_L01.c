/* Update__10IdleSearchf -- 452 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns an idle enemy slowly from side to side. At each end of the swing it plays the waiting
 * animation for a while, then the turning animation again.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby {
    VEC3 right;                             /* 0x00 */
    float field_0C;
    VEC3 forward;                           /* 0x10 */
    float field_1C;
    VEC3 up;                                /* 0x20 */
    float field_2C;
} Moby;

typedef struct IdleSearchConfig {
    unsigned int turnAnim;                  /* 0x00 */
    unsigned int waitAnim;                  /* 0x04 */
    int unk_08;
    int waitFrames;                         /* 0x0C */
} IdleSearchConfig;

/* The swing is a vector that turns by a fixed step on each frame. */
typedef struct IdleSearchData {
    float speed;                            /* 0x00 */
    float angle;                            /* 0x04 */
    float stepCos;                          /* 0x08 */
    float stepSin;                          /* 0x0C */
    int waitFrames;                         /* 0x10 */
} IdleSearchData;

typedef struct IdleSearchOwner {
    char pad_00[0xC];
    IdleSearchData *data;                   /* 0x0C */
    Moby *moby;                             /* 0x10 */
} IdleSearchOwner;

typedef struct IdleSearch {
    int unk_00;
    IdleSearchOwner *owner;                 /* 0x04 */
    int unk_08;
    const IdleSearchConfig *config;         /* 0x0C */
} IdleSearch;

extern float cosf(float x);
extern float sqrtf(float x);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern void LeftMulRotateAxisYInternal__FP4VEC3T0PC4VEC3T2ff(VEC3 *outX, VEC3 *outZ, const VEC3 *inX, const VEC3 *inZ, float sinA, float cosA);

static __inline__ void RotateAxisY(Moby *moby, float angle)
{
    float cosA = cosf(angle);
    float sinA = sqrtf(1.0f - cosA * cosA);

    if (angle < 0.0f)
        sinA = -sinA;
    LeftMulRotateAxisYInternal__FP4VEC3T0PC4VEC3T2ff(&moby->right, &moby->up, &moby->right, &moby->up, sinA, cosA);
}

void Update__10IdleSearchf(IdleSearch *self, float dt)
{
    IdleSearchData *data = self->owner->data;
    Moby *moby = self->owner->moby;

    if (data->waitFrames > 0) {
        if (--data->waitFrames <= 0)
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->turnAnim, 0.125f, 0, 1, 0.0f);
    } else {
        float angle = data->angle;
        float speed = data->speed;
        float newAngle = data->stepCos * angle + data->stepSin * speed;
        float newSpeed = data->stepCos * speed - data->stepSin * angle;

        data->angle = newAngle;
        data->speed = newSpeed;
        RotateAxisY(moby, newAngle - angle);
        MOBY_Moved__FP4Moby(moby);
        if ((speed >= 0.0f && newSpeed <= 0.0f) || (speed <= 0.0f && newSpeed >= 0.0f)) {
            data->waitFrames = self->config->waitFrames;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->waitAnim, 0.125f, 0, 1, 0.0f);
        }
    }
}
