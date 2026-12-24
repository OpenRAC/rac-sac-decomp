/* Begin__12TurnAndMelee -- 420 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the attack's data, then starts the melee animation when the moby already
 * faces its target or the turning animation when it does not.
 * The turning animation is also started first, before that choice, as in the retail
 * code.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, z;
} VEC2;

typedef struct {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct {
    float timer;                    /* 0x00 */
    char pad_04[4];
    VEC2 direction;                 /* 0x08 */
    unsigned char attacking;        /* 0x10 */
} TurnAndMeleeData;

typedef struct {
    char pad_00[0xC];
    TurnAndMeleeData *data;         /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct {
    unsigned int meleeAnim;         /* 0x00 */
    char pad_04[4];
    unsigned int turnAnim;          /* 0x08 */
    char pad_0C[0x18];
    float facingLimit;              /* 0x24 */
} TurnAndMeleeConfig;

typedef struct {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[4];
    TurnAndMeleeConfig *config;     /* 0x0C */
    unsigned int *target;           /* 0x10 */
} TurnAndMelee;

extern VEC3 G_ZeroVector;
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern float sqrtf(float x);

/* Gives a vector a new length unless it is almost zero. */
static __inline__ void SetLength2(VEC2 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (!(scale < 9.53674316e-07f)) {
        scale = length / sqrtf(scale);
        v->x = scale * v->x;
        v->z = scale * v->z;
    }
}

void Begin__12TurnAndMelee(TurnAndMelee *self)
{
    Moby *moby = self->machine->moby;
    TurnAndMeleeData *data = self->machine->data;
    VEC3 *target;
    VEC2 toMoby;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->turnAnim, 0.125f, 0, 1, 0.0f);
    data->direction.x = G_ZeroVector.x;
    data->direction.z = G_ZeroVector.z;
    data->timer = 0.0f;
    target = ENEMYTARGET_GetTargetPos__FUi(*self->target);
    toMoby.x = moby->pos.x - target->x;
    toMoby.z = moby->pos.z - target->z;
    SetLength2(&toMoby, 1.0f);
    if (toMoby.x * moby->forward.x + toMoby.z * moby->forward.z <= self->config->facingLimit) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->meleeAnim, 0.125f, 0, 1, 0.0f);
        data->attacking = 1;
    } else {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->turnAnim, 0.125f, 0, 1, 0.0f);
        data->attacking = 0;
    }
}
