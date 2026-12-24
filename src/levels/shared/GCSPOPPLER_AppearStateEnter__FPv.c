/* GCSPOPPLER_AppearStateEnter__FPv -- 1156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the flight of a poppler from its start point to its goal: moves the
 * goal back by half the velocity, plans the speed curve, builds a basis along
 * the path, picks a random roll axis with its angle and starts the wiggle
 * motor.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_111E38.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    VEC3 side;
    VEC3 up;
    VEC3 forward;
} MATRIX3;

typedef struct {
    char pad_000[0xC];
    float speed; /* 0x0C */
    float acceleration; /* 0x10 */
    float turn; /* 0x14 */
    char pad_018[0x114 - 0x18];
    char motor[4]; /* 0x114 */
} GCSPOPPLER_Config;

typedef struct {
    int *unk_00;
    int state;
    float time; /* 0x08 */
    float rate; /* 0x0C */
    float ease; /* 0x10 */
    float ease_in; /* 0x14 */
    float ease_out; /* 0x18 */
    VEC3 delta; /* 0x1C */
    MATRIX3 basis; /* 0x28 */
    unsigned char done; /* 0x4C */
    float ramp; /* 0x50 */
    float cruise; /* 0x54 */
    VEC3 axis; /* 0x58 */
    float angle; /* 0x64 */
    int unk_68;
    VEC3 velocity; /* 0x6C */
    int unk_78;
    MATRIX3 orientation; /* 0x7C */
    VEC3 position; /* 0xA0 */
    char pad_AC[0x110 - 0xAC];
    char motor[0x110]; /* 0x110 */
    VEC3 start; /* 0x220 */
    VEC3 goal; /* 0x22C */
    char pad_238[0x254 - 0x238];
    GCSPOPPLER_Config *config; /* 0x254 */
    char pad_258[0x2CC - 0x258];
    float alpha; /* 0x2CC */
} GCSPOPPLER_Actor;

extern MATRIX3 D_L24_003A3078;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern void MU_FitSCurveTail__FPfN20fff(float *ramp, float *time, float *ease, float distance, float speed, float acceleration);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *side, VEC3 *up, VEC3 *forward, VEC3 *reference, VEC3 *alternate);
extern void RotateVec3__FP4VEC3PC4VEC3T1ff(VEC3 *out, VEC3 *v, VEC3 *axis, float s, float c);
extern void VEC_CopyMat__FP7MATRIX3PC7MATRIX3(MATRIX3 *out, MATRIX3 *in);
extern char *GCSENEMY_MotorSetActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_v(char *anim, void (*callback)(void *out, void *entry, float scale));
extern void GCSENEMY_WiggleMotorReset__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfig(char *entry, char *preset);
extern void GCSENEMY_WiggleMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(void *out, void *entry, float scale);

static __inline__ void AddScaled(VEC3 *d, VEC3 *a, VEC3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void Sub(VEC3 *d, VEC3 *a, VEC3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Copy3(VEC3 *d, VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ float Dot(VEC3 *a, VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void BuildBasis(MATRIX3 *out, VEC3 *forward, MATRIX3 *world)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&out->side, &out->up, forward, &world->up, &world->side);
    Copy3(&out->forward, forward);
}

static __inline__ float Sign(float x)
{
    float sign;

    sign = 1.0f;
    if (x < 0.0f) {
        sign = -1.0f;
    }
    return sign;
}

static __inline__ void NormalizeOr(VEC3 *d, VEC3 *v, VEC3 *fallback)
{
    float len;
    float inv;

    len = Dot(v, v);
    if (len < 9.5367431640625e-07f) {
        Copy3(d, fallback);
    } else {
        inv = 1.0f / sqrtf(len);
        d->x = inv * v->x;
        d->y = inv * v->y;
        d->z = inv * v->z;
    }
}

static __inline__ float RandRange(float lo, float hi)
{
    float span;

    span = hi - lo;
    return lo + span * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ float Sine(float c, float angle)
{
    float s2;
    float s;

    s2 = 1.0f - c * c;
    s = sqrtf(s2);
    if (angle < 0.0f) {
        s = -s;
    }
    return s;
}

void GCSPOPPLER_AppearStateEnter__FPv(void *actor)
{
    GCSPOPPLER_Actor *self = actor;
    VEC3 delta;
    VEC3 direction;
    MATRIX3 basis;
    VEC3 axis;
    float ramp;
    float time;
    float ease;
    GCSPOPPLER_Config *config;
    MATRIX3 *world;
    float speed;
    float acceleration;
    float distance;
    float rate;
    float fraction;
    float offset;
    float cruise;
    float angle;
    float c;
    float s;
    float roll;

    config = self->config;
    world = &D_L24_003A3078;
    AddScaled(&self->goal, &self->goal, &self->velocity, -0.5f);
    Sub(&delta, &self->goal, &self->start);
    NormalizeOr(&direction, &delta, &world->forward);
    speed = config->speed;
    acceleration = config->acceleration;
    distance = Length(&delta);
    MU_FitSCurveTail__FPfN20fff(&ramp, &time, &ease, distance, speed, acceleration);
    rate = 1.0f / time;
    fraction = ramp * rate;
    cruise = 1.0f / (1.0f - fraction);
    offset = -fraction * cruise;
    BuildBasis(&basis, &direction, world);
    angle = RandRange(-3.1415927410125732f, 3.1415927410125732f);
    c = cosf(angle);
    s = Sine(c, angle);
    RotateVec3__FP4VEC3PC4VEC3T1ff(&axis, &basis.up, &basis.forward, s, c);
    roll = -atan2f(2.0f * c * Dot(&basis.side, &axis), 2.0f * c * c - 1.0f);
    self->time = 0.0f;
    self->rate = rate;
    self->ease = ease;
    self->ease_in = 1.0f / ease;
    self->ease_out = 1.0f / (2.0f - ease);
    self->delta = delta;
    self->basis = basis;
    self->ramp = offset;
    self->cruise = cruise;
    self->done = 0;
    self->axis = axis;
    self->angle = roll + config->turn * Sign(roll);
    VEC_CopyMat__FP7MATRIX3PC7MATRIX3(&self->orientation, &basis);
    Copy3(&self->position, &self->start);
    GCSENEMY_WiggleMotorReset__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfig(GCSENEMY_MotorSetActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_v(self->motor, GCSENEMY_WiggleMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf), config->motor);
    self->alpha = 1.0f;
}
