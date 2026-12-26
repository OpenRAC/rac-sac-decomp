/* Update__22SensorDogState_Correctf -- 1056 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Corrects the course of the sensor dog after a leap: first it finishes the slide along the floor, then it
 * turns towards the player and goes back to the chase.
 *
 * It takes the direction to the player in both parts. As in the retail code, the height of that direction is
 * stored first and then overwritten with zero.
 *
 * When a direction is too short, NormalizeOr takes another one. The second call gives it the direction
 * that is already there, so that copy does nothing and the compiler removes it. The retail code shows it
 * only in the choice of the registers.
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
    char pad_000[0x14];
    unsigned int anim;              /* 0x014 */
    float travel;                   /* 0x018 */
    char translator[0x68];          /* 0x01C */
    char machine[0x5C];             /* 0x084 */
    SensorDogSteer leapSteer;       /* 0x0E0 */
    SensorDogSteer steer;           /* 0x11C */
    char pad_158[0x38];
    char idle[0xC];                 /* 0x190 */
    char chase[0xC];                /* 0x19C */
} SensorDogContent;

typedef struct Trigger Trigger;

typedef struct Navigate {
    char pad_00[0x10];
    const Trigger *area;            /* 0x10 */
} Navigate;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    float pad_0C;
    VEC3 up;                        /* 0x10 */
    float pad_1C;
    VEC3 forward;                   /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xA];
    unsigned char mode;             /* 0x46 */
    char pad_47[0xD];
    const Navigate *navigate;       /* 0x54 */
    SensorDogContent *state;        /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct SensorDogState_Correct {
    void *unk_00;
    StateMachine *machine;          /* 0x04 */
} SensorDogState_Correct;

extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);

extern void GU_AccelDescel2__FPffT0fff(float *value, float target, float *speed, float maxSpeed, float accel,
    float decel);

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int a);
extern void SetActiveState__12StateMachineP5State(void *machine, void *state);
extern float sqrtf(float x);
extern const VEC3 *AnimTranslator_GetFrameTrans__FP14AnimTranslator(void *translator);
extern void AnimTranslator_Stop__FP14AnimTranslator(void *translator);

extern int GU_MoveAlongFloor__FP4VEC4PC4VEC3P7TriggerPff(VEC3 *pos, const VEC3 *move, const Trigger *area,
    float *out, float height);

extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *navigate, VEC3 *pos, unsigned char *moved,
    unsigned int tries);

extern void SensorDog_Moved__FP4Moby(Moby *moby);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float damage, unsigned int flags);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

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
    GU_AccelDescel2__FPffT0fff(&value->x, target->x, &speed->x, maxSpeed, accel, decel);
    GU_AccelDescel2__FPffT0fff(&value->y, target->y, &speed->y, maxSpeed, accel, decel);
    GU_AccelDescel2__FPffT0fff(&value->z, target->z, &speed->z, maxSpeed, accel, decel);
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void Update__22SensorDogState_Correctf(SensorDogState_Correct *self, float dt)
{
    Moby *moby = self->machine->moby;
    const Navigate *navigate = moby->navigate;
    SensorDogContent *dog = moby->state;

    if (moby->mode == 11) {
        GU_MoveAlongFloor__FP4VEC4PC4VEC3P7TriggerPff(&moby->pos, AnimTranslator_GetFrameTrans__FP14AnimTranslator(dog->translator),
            navigate->area, 0, 0.2f);
        Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(navigate, &moby->pos, 0, 5);
        SensorDog_Moved__FP4Moby(moby);
        GU_DamageBreakables__FPC7MATRIX4ffUi(moby, 0.5f, 0.5f, 0);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            VEC3 delta;

            moby->mode = 12;
            AnimTranslator_Stop__FP14AnimTranslator(dog->translator);
            Copy(&dog->steer.direction, &moby->forward);
            Subtract(&delta, ENEMYTARGET_GetTargetPos__FUi(0), &moby->pos);
            delta.y = 0.0f;
            if (Dot(&moby->right, &delta) >= 0.0f)
                dog->anim = 0x11;
            else
                dog->anim = 0x13;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, dog->anim, 0.125f, 0, 1, 0.0f);
        }
    } else {
        Subtract(&dog->steer.target, ENEMYTARGET_GetTargetPos__FUi(0), &moby->pos);
        dog->steer.target.y = 0.0f;
        NormalizeOr(&dog->steer.target, &dog->steer.target, &moby->forward);
        Turn(&dog->steer.direction, &dog->steer.target, &dog->steer.speed, dog->steer.maxSpeed, dog->steer.accel,
            dog->steer.decel);
        NormalizeOr(&moby->forward, &dog->steer.direction, &moby->forward);
        Cross(&moby->right, &moby->up, &moby->forward);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            SetActiveState__12StateMachineP5State(dog->machine, dog->chase);
    }
}
