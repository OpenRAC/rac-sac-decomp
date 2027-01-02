/* GCSLANCER_AppearStateUpdate__FPv -- 528 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Plays the arrival of a lancer on the mission screen: it slides in from an
 * offset with an eased progress, fades and then changes state.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct MATRIX43;
struct MotorData;
typedef void (*MotorUpdate)(struct MATRIX43 *matrix, struct MotorData *data, float dt);

typedef struct Motor {
    int words[68];
} Motor;

typedef struct Self {
    int f00;                                /* 0x00 */
    int state;                              /* 0x04 */
    float progress;                         /* 0x08 */
    float speed;                            /* 0x0C */
    float slowDownAt;                       /* 0x10 */
    float slowDownScale;                    /* 0x14 */
    float slideScale;                       /* 0x18 */
    VEC3 offset;                            /* 0x1C */
    unsigned char motorStarted;             /* 0x28 */
    float fadeDelay;                        /* 0x2C */
    float fadeSpeed;                        /* 0x30 */
    char pad_34[0x84];
    VEC3 position;                          /* 0xB8 */
    char pad_C4[4];
    Motor motor;                            /* 0xC8 */
    VEC3 home;                              /* 0x1D8 */
    char pad_1E4[0xB8];
    float fade;                             /* 0x29C */
} Self;

typedef struct StateInfo {
    int f00;                                /* 0x00 */
    int f04;                                /* 0x04 */
    void (*enter)(Self *self);              /* 0x08 */
    void (*leave)(Self *self);              /* 0x0C */
    int rest[3];                            /* 0x10 */
} StateInfo;

typedef struct StateTable {
    const StateInfo *states;
} StateTable;

extern StateTable D_L24_0025B778;

extern void GCSENEMY_IdentityMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(
    struct MATRIX43 *matrix, struct MotorData *data, float dt);

extern void GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(
    Motor *motor, MotorUpdate update, float blendTime);

static __inline__ void VEC_Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void VEC_AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

/* Fast then slow: linear at first, then quadratic. */
static __inline__ float SlideAmount(float t, float scale, float slowDownAt, float slowDownScale)
{
    float left = scale - t * scale;

    if (slowDownAt * scale <= left) {
        return 2.0f * (t * scale);
    }
    return 1.0f - (1.0f - t) * slowDownScale * left;
}

static __inline__ float EaseInOut(float t)
{
    if (t < 0.5f) {
        return 2.0f * t * t;
    }
    return 1.0f - 2.0f * (1.0f - t) * (1.0f - t);
}

static __inline__ void ChangeState(Self *self, int state)
{
    const StateInfo *info = &D_L24_0025B778.states[self->state];

    if (info->leave != 0) {
        info->leave(self);
    }
    self->state = state;
    info = &D_L24_0025B778.states[state];
    if (info->enter != 0) {
        info->enter(self);
    }
}

void GCSLANCER_AppearStateUpdate__FPv(Self *self)
{
    float t = self->progress + self->speed;
    float fade;

    if (t >= 1.0f) {
        VEC_Add(&self->position, &self->home, &self->offset);
        ChangeState(self, 2);
        return;
    }
    self->progress = t;
    VEC_AddScaled(&self->position, &self->home, &self->offset,
        SlideAmount(t, self->slideScale, self->slowDownAt, self->slowDownScale));

    fade = t * self->fadeSpeed + self->fadeDelay;
    if (fade >= 0.0f) {
        if (!self->motorStarted) {
            self->motorStarted = 1;
            GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(
                &self->motor,
                GCSENEMY_IdentityMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf,
                1.0f / (0.35f * 25.0f));
        }
        self->fade = 1.0f - EaseInOut(fade);
    }
}
