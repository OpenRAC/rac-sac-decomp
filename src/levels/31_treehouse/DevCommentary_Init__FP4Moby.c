/* DevCommentary_Init__FP4Moby -- 488 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a commentary marker up with two random start angles, full opacity and a
 * squared trigger radius.
 */

typedef struct ApeInstance {
    char pad_00[0xA0];
    unsigned long long flags;       /* 0xA0 */
} ApeInstance;

typedef struct CommentaryParams {
    float radius;                   /* 0x00, squared by the init */
} CommentaryParams;

typedef struct CommentaryState {
    float bobSin, bobCos;           /* 0x00 */
    float spinSin, spinCos;         /* 0x08 */
    float unk_10;                   /* 0x10 */
} CommentaryState;

typedef struct Moby {
    char pad_00[0x4C];
    ApeInstance *object;            /* 0x4C */
    int pad_50;
    CommentaryParams *params;       /* 0x54 */
    CommentaryState *state;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    int pad_68;
    unsigned int color;             /* 0x6C */
    char pad_70[6];
    unsigned char drawDistance;     /* 0x76 */
} Moby;

extern float cosf(float x);
extern float sqrtf(float x);

/* Sine and cosine of an angle between -pi and pi. */
static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *sine = s;
    *cosine = c;
}

extern int rand(void);

static __inline__ float RandomRange(float min, float max)
{
    return min + (max - min) * (rand() * 4.656612873e-10f);
}

static __inline__ void SetBlendAlpha(ApeInstance *self, unsigned char alpha)
{
    self->flags = (self->flags & ~(0xFFULL << 41)) | ((unsigned long long)alpha << 41);
}

int DevCommentary_Init__FP4Moby(Moby *self)
{
    CommentaryParams *params = self->params;
    CommentaryState *state = self->state;

    SinCos(RandomRange(-3.1415927f, 3.1415927f), &state->bobSin, &state->bobCos);
    SinCos(RandomRange(-3.1415927f, 3.1415927f), &state->spinSin, &state->spinCos);
    self->drawDistance = 45;
    self->color = 0xFFFFFFFF;
    if (self->object != 0) {
        SetBlendAlpha(self->object, 255);
    }
    self->flags |= 0x40;
    params->radius *= params->radius;
    state->unk_10 = 0.0f;
    return 1;
}
