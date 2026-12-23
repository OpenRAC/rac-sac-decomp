/* Arena5SpotlightCtrl_Update__FP4Mobyf -- 2032 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs an arena spotlight: it patrols along a curve, moves towards a spotted
 * target, holds there with a pulsing colour, then returns to its patrol.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX43 {
    VEC3 row[4];                    /* 0x00 */
} MATRIX43;

typedef struct Curve Curve;
typedef struct Spotlight Spotlight;

typedef struct SpotlightParams {
    float tangent;                  /* 0x00 */
    float cosine;                   /* 0x04 */
    float sine;                     /* 0x08 */
    unsigned int color;             /* 0x0C */
} SpotlightParams;

typedef struct SpotlightCtrlProps {
    const Curve *curve;             /* 0x00 */
    float speed;                    /* 0x04 */
} SpotlightCtrlProps;

typedef struct SpotlightCtrlState {
    Spotlight *light;               /* 0x00 */
    MATRIX43 frame;                 /* 0x04 */
    VEC4 aim;                       /* 0x34 */
    VEC3 velocity;                  /* 0x44 */
    unsigned char reverse;          /* 0x50 */
    unsigned char curveIndex;       /* 0x51 */
    char pad_52[2];
    VEC3 target;                    /* 0x54 */
    SpotlightParams params;         /* 0x60 */
    char pad_70[0x10];
    float blendStep;                /* 0x80 */
    float blend;                    /* 0x84 */
    char pad_88[0x18];
    unsigned int sound;             /* 0xA0 */
} SpotlightCtrlState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    SpotlightCtrlProps *props;      /* 0x54 */
    SpotlightCtrlState *state;      /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

extern float sqrtf(float x);
extern float cosf(float x);
extern float atanf(float x);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(VEC4 *pos, VEC3 *velocity, const Curve *curve, unsigned char *index, float speed, float smooth, unsigned char reverse, VEC3 *tangent, float *t, unsigned char loop);
extern void Spotlight_UpdateMatrix__FP9SpotlightPC8MATRIX43(Spotlight *light, const MATRIX43 *frame);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int a, unsigned int b, float t);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void A5Spotlight_On__FP4Moby(Moby *moby);
extern void Arena5SpotlightCtrl_FindTargets__FP4Moby(Moby *moby);

#define PI 3.14159274f
#define SPOT_RADIUS 3.0f

enum {
    MODE_OFF = 0,
    MODE_PATROL = 1,
    MODE_CHASE = 2,
    MODE_ALERT = 3,
    MODE_HOLD = 4
};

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

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Lerp(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = a->x * (1.0f - t) + b->x * t;
    out->y = a->y * (1.0f - t) + b->y * t;
    out->z = a->z * (1.0f - t) + b->z * t;
}

static __inline__ float RadToDeg(float rad)
{
    return rad * 180.0f / PI;
}

static __inline__ float DegToRad(float deg)
{
    return deg * PI / 180.0f;
}

static __inline__ void SinCos(float rad, float *sine, float *cosine)
{
    float c = cosf(rad);
    float s = sqrtf(1.0f - c * c);

    if (rad < 0.0f) {
        s = -s;
    }
    *sine = s;
    *cosine = c;
}

/* Sets the half angle of the light cone, in degrees. */
static __inline__ void SetConeAngle(SpotlightParams *params, float angle)
{
    SinCos(DegToRad(angle), &params->sine, &params->cosine);
    params->tangent = params->sine / params->cosine;
}

/* Builds a frame around a forward axis. */
static __inline__ void MakeLookAt(MATRIX43 *out, const VEC3 *forward)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&out->row[0], &out->row[1], forward);
    Copy(&out->row[2], forward);
}

/* Points the light at the aimed position with a cone of constant width there. */
static __inline__ void PointLight(Moby *moby, SpotlightCtrlState *state)
{
    VEC3 dir;
    float length;

    Subtract(&dir, (VEC3 *)&state->aim, &moby->pos);
    length = Length(&dir);
    Scale(&dir, &dir, 1.0f / length);
    SetConeAngle(&state->params, RadToDeg(atanf(SPOT_RADIUS / length)));
    MakeLookAt(&state->frame, &dir);
    Spotlight_UpdateMatrix__FP9SpotlightPC8MATRIX43(state->light, &state->frame);
}

/* Pulses the colour of the light between its two alert colours. */
static __inline__ void PulseColor(SpotlightCtrlState *state)
{
    state->blend += state->blendStep;
    if (state->blend <= 0.0f || state->blend >= 1.0f) {
        state->blendStep = -state->blendStep;
    }
    state->params.color = COLOR_Lerp__FUiUif(0xCC55FFFF, 0xCC5555FF, state->blend);
}

void Arena5SpotlightCtrl_Update__FP4Mobyf(Moby *moby, float dt)
{
    SpotlightCtrlState *state = moby->state;
    SpotlightCtrlProps *props = moby->props;

    if (state->light == 0) {
        A5Spotlight_On__FP4Moby(moby);
    }
    switch (moby->mode) {
    case MODE_OFF:
        break;
    case MODE_PATROL:
        state->params.color = 0xFF90FFFF;
        if (GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(&state->aim, &state->velocity, props->curve, &state->curveIndex, props->speed, 1.2f, state->reverse, 0, 0, 1)) {
            state->reverse ^= 1;
        }
        PointLight(moby, state);
        Arena5SpotlightCtrl_FindTargets__FP4Moby(moby);
        break;
    case MODE_CHASE:
        Lerp((VEC3 *)&state->aim, (VEC3 *)&state->aim, &state->target, 0.05f);
        PointLight(moby, state);
        Arena5SpotlightCtrl_FindTargets__FP4Moby(moby);
        moby->timer -= 1.0f;
        if (moby->timer == 0.0f) {
            moby->mode = MODE_PATROL;
        }
        break;
    case MODE_ALERT:
        PulseColor(state);
        Lerp((VEC3 *)&state->aim, (VEC3 *)&state->aim, &state->target, 0.05f);
        if (state->aim.x - state->target.x < 0.05f && state->aim.y - state->target.y < 0.05f && state->aim.z - state->target.z < 0.05f) {
            moby->mode = MODE_HOLD;
            break;
        }
        PointLight(moby, state);
        moby->timer -= 1.0f;
        if (moby->timer == 0.0f) {
            MOBY_StopSound__FUi(state->sound);
            moby->mode = MODE_PATROL;
        }
        break;
    case MODE_HOLD:
        PulseColor(state);
        moby->timer -= 1.0f;
        if (moby->timer == 0.0f) {
            MOBY_StopSound__FUi(state->sound);
            moby->mode = MODE_PATROL;
        }
        break;
    }
}
