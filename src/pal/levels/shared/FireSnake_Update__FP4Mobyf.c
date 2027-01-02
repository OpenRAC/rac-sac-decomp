/* FireSnake_Update__FP4Mobyf -- 2248 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the fire snake of the plasma whip: its head chases a point orbiting
 * the owner, every other segment follows the one before it, and the segments
 * leave fire behind until the snake has faded out.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x0 */
    unsigned int word_04;           /* 0x4 */
} SOUND_ASSET_HANDLE;

typedef struct VEC3 {
    float x;                        /* 0x0 */
    float y;                        /* 0x4 */
    float z;                        /* 0x8 */
} VEC3;

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct FireSnakeOscillator {
    char pad_00[0x20];
} FireSnakeOscillator;

typedef struct SnakeOwner {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x19C];
    float groundHeight;             /* 0x1D8 */
} SnakeOwner;

typedef struct FireSnakeState {
    SnakeOwner *owner;              /* 0x000 */
    VEC3 points[10];                /* 0x004 */
    VEC3 velocities[10];            /* 0x07C */
    VEC3 direction;                 /* 0x0F4 */
    VEC3 ownerPos;                  /* 0x100 */
    Line_Group line;                /* 0x10C */
    FireSnakeOscillator oscillators[10]; /* 0x16C */
    char pad_2AC[0x18];
    unsigned int sound;             /* 0x2C4 */
    unsigned char transformed;      /* 0x2C8 */
} FireSnakeState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    FireSnakeState *state;          /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct PlasmaWhipConfig {
    char pad_00[4];
    float fadeTime;                 /* 0x4 */
} PlasmaWhipConfig;

extern float sqrtf(float x);
extern int GADGET_IsTransformed__FUi(unsigned int id);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern const SOUND_ASSET_HANDLE *PlasmaWhip_Get__F15PlasmaWhipSound(int sound);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol,
                                                                 float pitch, int b, float dist, unsigned char c, int d);
extern void MOBY_DestroyMobyCompletely__FP4Mobyb(Moby *moby, int b);
extern unsigned int PlasmaWhipShared_GetLineColor__Fv(void);
extern const PlasmaWhipConfig *PlasmaWhipShared_GetConfig__Fv(void);
extern void BendyLine_SetColor__FP10Line_GroupUi(Line_Group *line, unsigned int color);
extern void FireSnake_UpdateOrbit__FP4MobyP4VEC3(Moby *moby, VEC3 *out);
extern void FireSnakeOscillator_Update__FP19FireSnakeOscillatorP4VEC3PC4VEC3(FireSnakeOscillator *osc, VEC3 *velocity,
                                                                             const VEC3 *direction);
extern void FireSnake_AddFire__FPC4VEC3T0(const VEC3 *pos, const VEC3 *offset);
extern void FireSnake_Collision__FP4Moby(Moby *moby);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *d, float s)
{
    v->x += d->x * s;
    v->y += d->y * s;
    v->z += d->z * s;
}

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ float LengthSq(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

/* Normalizes the vector and returns the length it had. */
static __inline__ float Normalize(VEC3 *v)
{
    float lenSq = LengthSq(v);
    float len;

    if (lenSq < 9.53674316e-07f)
        return 0.0f;
    len = sqrtf(lenSq);
    Scale(v, 1.0f / len);
    return len;
}

/* Normalizes the vector, or takes the fallback when it is too short. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *in, const VEC3 *fallback)
{
    float lenSq = LengthSq(in);
    float len;
    float inv;

    if (lenSq < 9.53674316e-07f) {
        Copy(out, fallback);
        return;
    }
    len = sqrtf(lenSq);
    inv = 1.0f / len;
    Set(out, inv * in->x, inv * in->y, inv * in->z);
}

static __inline__ unsigned char TryNormalize(VEC3 *out, const VEC3 *in)
{
    float lenSq = LengthSq(in);
    float len;
    float inv;

    if (lenSq < 9.53674316e-07f)
        return 0;
    len = sqrtf(lenSq);
    inv = 1.0f / len;
    Set(out, inv * in->x, inv * in->y, inv * in->z);
    return 1;
}

/* Accelerates a segment toward a target, the harder the farther away it is. */
static __inline__ void PullToward(VEC3 *velocity, const VEC3 *point, const VEC3 *target, float strength)
{
    VEC3 offset;

    Sub(&offset, target, point);
    AddScaled(velocity, &offset, strength * Normalize(&offset));
}

void FireSnake_Update__FP4Mobyf(Moby *self, float dt)
{
    FireSnakeState *state = self->state;
    VEC3 orbit;
    VEC3 moved;
    VEC3 last;
    VEC3 direction;
    const VEC3 *ownerPos;
    unsigned int color;
    VEC3 *point;
    VEC3 *velocity;
    float ground;
    int burning;
    int i;

    if (!state->transformed && GADGET_IsTransformed__FUi(7)) {
        state->transformed = 1;
        MOBY_StopSound__FUi(state->sound);
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
            self, PlasmaWhip_Get__F15PlasmaWhipSound(7), 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }

    ownerPos = &state->owner->pos;
    burning = 1;
    color = PlasmaWhipShared_GetLineColor__Fv();
    if (self->mode == 1) {
        float fade;
        unsigned int alpha;

        self->timer -= 1.0f;
        if (self->timer <= 0.0f) {
            MOBY_DestroyMobyCompletely__FP4Mobyb(self, 1);
            return;
        }
        alpha = (color >> 24) & 0xFF;
        fade = self->timer / 12.0f;
        alpha = alpha * fade;
        BendyLine_SetColor__FP10Line_GroupUi(&state->line, (color & 0xFFFFFF) | (alpha << 24));
        if (self->timer <= PlasmaWhipShared_GetConfig__Fv()->fadeTime)
            burning = 0;
    } else {
        BendyLine_SetColor__FP10Line_GroupUi(&state->line, color);
    }

    FireSnake_UpdateOrbit__FP4MobyP4VEC3(self, &orbit);
    Sub(&moved, ownerPos, &state->ownerPos);
    Copy(&state->ownerPos, ownerPos);
    Scale(&moved, 0.5f);
    ground = state->owner->groundHeight + 0.1f;

    point = &state->points[0];
    velocity = &state->velocities[0];
    Scale(velocity, 0.15f);
    Add(point, &moved);
    PullToward(velocity, point, &orbit, 450.0f * (1.0f / 25.0f) * (1.0f / 25.0f));
    FireSnakeOscillator_Update__FP19FireSnakeOscillatorP4VEC3PC4VEC3(&state->oscillators[0], velocity,
                                                                     &state->direction);
    Add(point, velocity);
    Negate(&direction, velocity);
    NormalizeOr(&direction, &direction, &state->direction);
    Copy(&state->direction, &direction);
    if (point->y < ground)
        point->y = ground;
    Copy(&last, point);

    for (i = 1; i < 10; i++) {
        VEC3 target;

        velocity = &state->velocities[i];
        point = &state->points[i];
        Scale(velocity, 0.15f);
        Add(point, &moved);
        Set(&target, last.x + direction.x * 0.2f, last.y + direction.y * 0.2f, last.z + direction.z * 0.2f);
        PullToward(velocity, point, &target, 450.0f * (1.0f / 25.0f) * (1.0f / 25.0f));
        FireSnakeOscillator_Update__FP19FireSnakeOscillatorP4VEC3PC4VEC3(&state->oscillators[i], velocity, &direction);
        Add(point, velocity);
        if (point->y < ground)
            point->y = ground;
        {
            VEC3 offset;

            Sub(&offset, point, &last);
            if (burning)
                FireSnake_AddFire__FPC4VEC3T0(&last, &offset);
            if (TryNormalize(&offset, &offset))
                Copy(&direction, &offset);
        }
        Copy(&last, point);
    }

    FireSnake_Collision__FP4Moby(self);
    Copy(&self->pos, &state->points[0]);
}
