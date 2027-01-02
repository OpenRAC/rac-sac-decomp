/* ArenaWeight_Update__FP4Mobyf -- 460 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves an arena weight: it drops to its rest height, then hovers there on a
 * spring, and once thrown it flies until it hits something or its time is up.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct WeightState {
    char pad_00[4];
    float restHeight;               /* 0x04 */
    float springSpeed;              /* 0x08 */
    float fallSpeed;                /* 0x0C */
    float fallRate;                 /* 0x10 */
    VEC3 velocity;                  /* 0x14 */
    float flightTime;               /* 0x20 */
} WeightState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    WeightState *state;             /* 0x58 */
} Moby;

typedef struct SpringCoef {
    float posPos;                   /* 0x00 */
    float posVel;                   /* 0x04 */
    float velPos;                   /* 0x08 */
    float velVel;                   /* 0x0C */
} SpringCoef;

enum {
    WEIGHT_HOVER = 0,
    WEIGHT_DROP = 1,
    WEIGHT_THROWN = 2
};

extern SpringCoef D_L14_003DC580;

extern float expf(float x);
extern int ArenaWeight_UpdateCollision__FP4Moby(Moby *moby);
extern void ArenaWeight_BlowUp__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

/* One step of a critically damped spring towards the rest height. */
static __inline__ void StepDrop(float *height, WeightState *state)
{
    float decay = expf(-state->fallRate);
    float rest = state->restHeight;
    float offset = *height - rest;
    float change = (state->fallSpeed + offset * state->fallRate) * decay;
    float next = change + offset * decay;

    state->fallSpeed = change - next * state->fallRate;
    *height = next + rest;
}

/* One step of a spring whose coefficients were computed beforehand. */
static __inline__ void StepSpring(const SpringCoef *spring, float *value, float *speed, const float *target)
{
    float offset = *value - *target;
    float oldSpeed = *speed;
    float next = *target + (spring->posPos * offset + spring->posVel * oldSpeed);

    *speed = spring->velPos * offset + spring->velVel * oldSpeed;
    *value = next;
}

static __inline__ void AddVector(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

static __inline__ int IsFlightOver(const WeightState *state)
{
    return state->flightTime > 41.0f;
}

void ArenaWeight_Update__FP4Mobyf(Moby *self, float dt)
{
    WeightState *state = self->state;

    if (self->mode == WEIGHT_DROP) {
        StepDrop(&self->pos.y, state);
        if (state->restHeight - self->pos.y < 0.01f) {
            state->springSpeed = state->fallSpeed * 25.0f;
            self->mode = WEIGHT_HOVER;
        }
    } else if (self->mode == WEIGHT_HOVER) {
        StepSpring(&D_L14_003DC580, &self->pos.y, &state->springSpeed, &state->restHeight);
    } else if (self->mode == WEIGHT_THROWN) {
        int hit = ArenaWeight_UpdateCollision__FP4Moby(self);

        if (IsFlightOver(state) || hit) {
            ArenaWeight_BlowUp__FP4Moby(self);
            MOBY_DestroyMoby__FP4MobybN21(self, 0, 1, 1);
        } else {
            AddVector(&self->pos, &state->velocity);
            state->flightTime += 1.0f;
        }
    }
}
