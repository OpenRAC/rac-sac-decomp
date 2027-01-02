/* TieRotator_Init__FP4Moby -- 404 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Prepares a tie that turns between two angles: picks the first angle to go to
 * and its speed, then turns the tie back by its range to the starting position.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct TieLink {
    MATRIX4 *tie;                   /* 0x00 */
} TieLink;

typedef struct TieRotatorParams {
    float minAngle;                 /* 0x00 */
    float range;                    /* 0x04 */
    float speed;                    /* 0x08 */
    TieLink link;                   /* 0x0C */
    unsigned char random;           /* 0x10 */
    float slope;                    /* 0x14 */
    float wait;                     /* 0x18 */
} TieRotatorParams;

typedef struct TieRotatorState {
    float angle;                    /* 0x00 */
    float timer;                    /* 0x04 */
    float from;                     /* 0x08 */
    float to;                       /* 0x0C */
    float rate;                     /* 0x10 */
    float t;                        /* 0x14 */
} TieRotatorState;

typedef struct Moby {
    char pad_00[0x10];
    VEC3 forward;                   /* 0x10 */
    char pad_1C[0x38];
    TieRotatorParams *params;       /* 0x54 */
    TieRotatorState *state;         /* 0x58 */
} Moby;

extern int rand(void);
extern unsigned int MOBY_InitTieLink__FP7TieLink(TieLink *link);
extern void VEC_ConstructRotAxisMat4__FP7MATRIX4ffff(MATRIX4 *out, float x, float y, float z, float angle);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : (*high < *value ? high : value);
}

static __inline__ float ClampFloat(float *value, float low, float high)
{
    return *Clamp(value, &low, &high);
}

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * (rand() * (1.0f / 2147483648.0f));
}

int TieRotator_Init__FP4Moby(Moby *self)
{
    TieRotatorParams *params = self->params;
    TieRotatorState *state = self->state;
    MATRIX4 rotation;

    params->slope = ClampFloat(&params->slope, 0.0f, 1.0f);
    if (MOBY_InitTieLink__FP7TieLink(&params->link) == 0) {
        return 0;
    }
    state->angle = 0.0f;
    state->timer = params->wait;
    state->from = 0.0f;
    if (params->random) {
        state->to = RandomFloat(state->angle, params->minAngle + params->range);
    } else {
        state->to = params->minAngle + params->range;
    }
    state->t = 0.0f;
    state->rate = 1.0f / (state->to / params->speed * 25.0f);
    VEC_ConstructRotAxisMat4__FP7MATRIX4ffff(&rotation, self->forward.x, self->forward.y, self->forward.z,
        -params->range * 3.14159274f / 180.0f);
    VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(params->link.tie, &rotation, params->link.tie);
    return 1;
}
