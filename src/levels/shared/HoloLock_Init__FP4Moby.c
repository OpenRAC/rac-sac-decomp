/* HoloLock_Init__FP4Moby -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a holo lock: the sine and cosine of its two angles, its timers and
 * its transparent tint. One local holds first the two angles and then the start
 * value of the timers.
 */

typedef struct LockState {
    float sinTurn;                  /* 0x00 */
    float cosTurn;                  /* 0x04 */
    float sinStep;                  /* 0x08 */
    float cosStep;                  /* 0x0C */
    unsigned char field_10;         /* 0x10 */
    unsigned char field_11;         /* 0x11 */
    unsigned char field_12;         /* 0x12 */
    float field_14;                 /* 0x14 */
    float field_18;                 /* 0x18 */
} LockState;

typedef struct ApeObj {
    char pad_00[0xA0];
    unsigned long long field_A0 : 41;       /* 0xA0 */
    unsigned long long alpha : 8;
    unsigned long long field_A6 : 15;
} ApeObj;

typedef struct Moby {
    char pad_00[0x4C];
    ApeObj *object;                 /* 0x4C */
    char pad_50[0x08];
    LockState *state;               /* 0x58 */
    char pad_5C[0x08];
    unsigned int flags;             /* 0x64 */
    unsigned int tint;              /* 0x68 */
    unsigned int color;             /* 0x6C */
} Moby;

extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float SineOf(float cosine)
{
    float square = 1.0f - cosine * cosine;

    return sqrtf(square);
}

static __inline__ void SetTurn(LockState *state, float sine, float cosine)
{
    state->cosTurn = cosine;
    state->sinTurn = sine;
}

static __inline__ void SetStep(LockState *state, float sine, float cosine)
{
    state->sinStep = sine;
    state->cosStep = cosine;
}

int HoloLock_Init__FP4Moby(Moby *self)
{
    LockState *state = self->state;
    float value = 3.14159274f;
    float turn = cosf(value);
    float step;

    SetTurn(state, SineOf(turn), turn);
    value = 0.1f;
    step = cosf(value);
    value = 0.0f;
    SetStep(state, SineOf(step), step);
    state->field_11 = 0;
    state->field_12 = 0;
    state->field_10 = 0;
    state->field_14 = value;
    state->field_18 = value;
    self->tint = 0x99FFFF60;
    self->color = 0x99FFFF60;
    self->flags |= 0x40;
    if (self->object != 0) {
        self->object->alpha = 0x99;
    }
    return 1;
}
