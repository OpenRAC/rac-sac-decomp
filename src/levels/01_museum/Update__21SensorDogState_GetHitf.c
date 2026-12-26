/* Update__21SensorDogState_GetHitf -- 720 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the sensor dog reels from a hit it turns towards the player. Once the hit animation has ended it
 * goes back to its idle state.
 *
 * As in the retail code, the height of the direction to the player is stored first and then overwritten with
 * zero.
 *
 * When a direction is too short, NormalizeOr takes another one. The second call gives it the direction
 * that is already there, so that copy does nothing and the compiler removes it. The retail code shows it
 * only in the choice of two registers, which counts the uses of the old direction.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct SensorDogSteer {
    VEC3 direction;                 /* 0x00 */
    float pad_0C;
    VEC3 target;                    /* 0x10 */
    float pad_1C;
    VEC3 speed;                     /* 0x20 */
    float pad_2C;
    float maxSpeed;                 /* 0x30 */
    float accel;                    /* 0x34 */
    float decel;                    /* 0x38 */
} SensorDogSteer;

typedef struct SensorDogContent {
    char pad_000[0x84];
    char machine[0x5C];             /* 0x084 */
    SensorDogSteer steer;           /* 0x0E0 */
    char pad_11C[0x74];
    char idle[0xC];                 /* 0x190 */
} SensorDogContent;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    float pad_0C;
    VEC3 up;                        /* 0x10 */
    float pad_1C;
    VEC3 forward;                   /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    SensorDogContent *state;        /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct SensorDogState_GetHit {
    void *unk_00;
    StateMachine *machine;          /* 0x04 */
} SensorDogState_GetHit;

extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);

extern void GU_AccelDescel__FPffT0fff(float *value, float target, float *speed, float maxSpeed, float accel,
    float decel);

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int a);
extern void SetActiveState__12StateMachineP5State(void *machine, void *state);
extern float sqrtf(float x);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* Takes the fallback for vectors that are almost zero. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *in, const VEC3 *fallback)
{
    float lengthSq = in->x * in->x + in->y * in->y + in->z * in->z;

    if (lengthSq < 9.53674316e-07f) {
        Copy(out, fallback);
    } else {
        float scale = 1.0f / sqrtf(lengthSq);

        out->x = scale * in->x;
        out->y = scale * in->y;
        out->z = scale * in->z;
    }
}

static __inline__ void Turn(VEC3 *value, const VEC3 *target, VEC3 *speed, float maxSpeed, float accel, float decel)
{
    GU_AccelDescel__FPffT0fff(&value->x, target->x, &speed->x, maxSpeed, accel, decel);
    GU_AccelDescel__FPffT0fff(&value->y, target->y, &speed->y, maxSpeed, accel, decel);
    GU_AccelDescel__FPffT0fff(&value->z, target->z, &speed->z, maxSpeed, accel, decel);
}

void Update__21SensorDogState_GetHitf(SensorDogState_GetHit *self, float dt)
{
    Moby *moby = self->machine->moby;
    SensorDogContent *dog = moby->state;

    Subtract(&dog->steer.target, ENEMYTARGET_GetTargetPos__FUi(0), &moby->pos);
    dog->steer.target.y = 0.0f;
    NormalizeOr(&dog->steer.target, &dog->steer.target, &moby->forward);
    Turn(&dog->steer.direction, &dog->steer.target, &dog->steer.speed, dog->steer.maxSpeed, dog->steer.accel,
        dog->steer.decel);
    NormalizeOr(&moby->forward, &dog->steer.direction, &moby->forward);
    Cross(&moby->right, &moby->up, &moby->forward);
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
        SetActiveState__12StateMachineP5State(dog->machine, dog->idle);
}
