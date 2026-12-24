/* GCSMINI_AppearStateEnter__FPv -- 1156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares a mini to fly in from its start to its goal: plans the eased flight,
 * picks a random roll axis and the roll angle around the path, and starts the
 * wiggle motor.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_111E38.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct MATRIX43 MATRIX43;
typedef struct GCSENEMY_MotorInstanceData GCSENEMY_MotorInstanceData;
typedef struct GCSENEMY_WiggleMotorInstanceData GCSENEMY_WiggleMotorInstanceData;

typedef struct GCSENEMY_Motor {
    char pad_00[0x110];
} GCSENEMY_Motor;

typedef struct GCSENEMY_WiggleMotorConfig {
    char pad_00[4];
} GCSENEMY_WiggleMotorConfig;

typedef struct GCSMINI_Config {
    char pad_00[0xC];
    float appearSpeed;                      /* 0x0C */
    float appearAcceleration;               /* 0x10 */
    float appearRoll;                       /* 0x14 */
    char pad_18[0xFC];
    GCSENEMY_WiggleMotorConfig wiggle;      /* 0x114 */
} GCSMINI_Config;

typedef struct GCSMINI_Actor {
    char pad_000[8];
    float progress;                         /* 0x008 */
    float rate;                             /* 0x00C */
    float ease;                             /* 0x010 */
    float invEase;                          /* 0x014 */
    float invEaseRest;                      /* 0x018 */
    VEC3 path;                              /* 0x01C */
    MATRIX3 pathMatrix;                     /* 0x028 */
    unsigned char unk_4C;                   /* 0x04C */
    float tailOffset;                       /* 0x050 */
    float tailScale;                        /* 0x054 */
    VEC3 rollAxis;                          /* 0x058 */
    float rollAngle;                        /* 0x064 */
    char pad_068[4];
    VEC3 formation;                         /* 0x06C */
    char pad_078[4];
    MATRIX3 matrix;                         /* 0x07C */
    VEC3 position;                          /* 0x0A0 */
    char pad_0AC[0x64];
    GCSENEMY_Motor motor;                   /* 0x110 */
    VEC3 start;                             /* 0x220 */
    VEC3 home;                              /* 0x22C */
    char pad_238[0x1C];
    const GCSMINI_Config *config;           /* 0x254 */
    char pad_258[0x74];
    float thrust;                           /* 0x2CC */
} GCSMINI_Actor;

extern const MATRIX3 D_L24_003A3078;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern void MU_FitSCurveTail__FPfN20fff(float *offset, float *time, float *ease, float distance,
    float speed, float acceleration);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up,
    const VEC3 *forward, const VEC3 *worldUp, const VEC3 *worldLeft);
extern void RotateVec3__FP4VEC3PC4VEC3T1ff(VEC3 *out, const VEC3 *v, const VEC3 *axis, float sine, float cosine);
extern void VEC_CopyMat__FP7MATRIX3PC7MATRIX3(MATRIX3 *out, const MATRIX3 *m);
extern GCSENEMY_WiggleMotorInstanceData *GCSENEMY_MotorSetActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_v(
    GCSENEMY_Motor *motor, void (*update)(MATRIX43 *, GCSENEMY_MotorInstanceData *, float));
extern void GCSENEMY_WiggleMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(MATRIX43 *matrix,
    GCSENEMY_MotorInstanceData *data, float weight);
extern void GCSENEMY_WiggleMotorReset__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfig(
    GCSENEMY_WiggleMotorInstanceData *data, const GCSENEMY_WiggleMotorConfig *config);

static __inline__ void AddScaled(VEC3 *d, const VEC3 *a, const VEC3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void Sub(VEC3 *d, const VEC3 *a, const VEC3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Copy3(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void BuildBasis(MATRIX3 *out, const VEC3 *forward, const MATRIX3 *world)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&out->row[0], &out->row[1], forward, &world->row[1], &world->row[0]);
    Copy3(&out->row[2], forward);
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

static __inline__ void NormalizeOr(VEC3 *d, const VEC3 *v, const VEC3 *fallback)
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

void GCSMINI_AppearStateEnter__FPv(GCSMINI_Actor *self)
{
    VEC3 delta;
    VEC3 direction;
    MATRIX3 basis;
    VEC3 axis;
    float ramp;
    float time;
    float ease;
    const GCSMINI_Config *config;
    const MATRIX3 *world;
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
    AddScaled(&self->home, &self->home, &self->formation, -0.5f);
    Sub(&delta, &self->home, &self->start);
    NormalizeOr(&direction, &delta, &world->row[2]);
    speed = config->appearSpeed;
    acceleration = config->appearAcceleration;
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
    RotateVec3__FP4VEC3PC4VEC3T1ff(&axis, &basis.row[1], &basis.row[2], s, c);
    roll = -atan2f(2.0f * c * Dot(&basis.row[0], &axis), 2.0f * c * c - 1.0f);
    self->progress = 0.0f;
    self->rate = rate;
    self->ease = ease;
    self->invEase = 1.0f / ease;
    self->invEaseRest = 1.0f / (2.0f - ease);
    self->path = delta;
    self->pathMatrix = basis;
    self->tailOffset = offset;
    self->tailScale = cruise;
    self->unk_4C = 0;
    self->rollAxis = axis;
    self->rollAngle = roll + config->appearRoll * Sign(roll);
    VEC_CopyMat__FP7MATRIX3PC7MATRIX3(&self->matrix, &basis);
    Copy3(&self->position, &self->start);
    GCSENEMY_WiggleMotorReset__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfig(
        GCSENEMY_MotorSetActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_v(&self->motor,
            GCSENEMY_WiggleMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf),
        &config->wiggle);
    self->thrust = 1.0f;
}
