/* GCSMINI_LaunchStateEnter__FPv -- 724 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Launches a small enemy: picks a random heading, speed and spin axis inside the
 * configured cones, turns the actor along the heading and starts its wiggle motor.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

struct MATRIX43;
struct MotorData;
typedef void (*MotorUpdate)(struct MATRIX43 *matrix, struct MotorData *data, float dt);

typedef struct Motor {
    int words[68];
} Motor;

typedef struct WiggleConfig {
    float unk_00;
} WiggleConfig;

typedef struct LaunchConfig {
    char pad_00[0x20];
    float headingCosine;                    /* 0x20 */
    float speedMin;                         /* 0x24 */
    float speedMax;                         /* 0x28 */
    float axisCosine;                       /* 0x2C */
    float axisScale;                        /* 0x30 */
    char pad_34[0xE0];
    WiggleConfig wiggle;                    /* 0x114 */
} LaunchConfig;

typedef struct Self {
    int unk_00;                             /* 0x00 */
    int state;                              /* 0x04 */
    VEC3 start;                             /* 0x08 */
    VEC3 velocity;                          /* 0x14 */
    VEC3 axis;                              /* 0x20 */
    float unk_2C;                           /* 0x2C */
    char pad_30[8];
    float time;                             /* 0x38 */
    unsigned char unk_3C;                   /* 0x3C */
    char pad_3D[0x2F];
    VEC3 unk_6C;                            /* 0x6C */
    char pad_78[4];
    MATRIX3 matrix;                         /* 0x7C */
    VEC3 position;                          /* 0xA0 */
    char pad_AC[0x64];
    Motor motor;                            /* 0x110 */
    VEC3 home;                              /* 0x220 */
    VEC3 unk_22C;                           /* 0x22C */
    char pad_238[0x1C];
    const LaunchConfig *config;             /* 0x254 */
    char pad_258[0x74];
    float fade;                             /* 0x2CC */
} Self;

extern MATRIX3 D_L24_003A3078;

extern int rand(void);
extern void MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(VEC3 *dst, const VEC3 *axis,
    float cosine, float turn);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up, const VEC3 *forward,
    const VEC3 *upHint, const VEC3 *leftHint);
extern void GCSENEMY_WiggleMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(
    struct MATRIX43 *matrix, struct MotorData *data, float dt);
extern struct MotorData *GCSENEMY_MotorSetActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_v(
    Motor *motor, MotorUpdate update);
extern void GCSENEMY_WiggleMotorReset__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfig(
    struct MotorData *data, const WiggleConfig *config);

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VEC_Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void VEC_ScaleAssign(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void VEC_AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ float Lerp(float from, float to, float amount)
{
    return from + (to - from) * amount;
}

/* Picks a direction inside the cone around axis, from two rand() results. */
static __inline__ void RandomDirectionInCone(VEC3 *out, const VEC3 *axis, float cosine,
    float roll, float turnRoll)
{
    MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(out, axis,
        Lerp(cosine, 1.0f, roll * 4.6566129e-10f), turnRoll * 2.9258362e-09f - 3.1415927f);
}

void GCSMINI_LaunchStateEnter__FPv(Self *self)
{
    const LaunchConfig *config = self->config;
    const MATRIX3 *axes = &D_L24_003A3078;
    VEC3 heading;
    float headingRoll = rand();
    float headingTurnRoll = rand();
    float speedRoll = rand();
    float axisRoll = rand();
    float axisTurnRoll = rand();
    float speed;

    VEC_AddScaled(&self->unk_22C, &self->unk_22C, &self->unk_6C, -0.5f);
    RandomDirectionInCone(&heading, &self->matrix.row[2], config->headingCosine, headingRoll,
        headingTurnRoll);
    speed = Lerp(config->speedMin, config->speedMax, speedRoll * 4.6566129e-10f);
    RandomDirectionInCone(&self->axis, &axes->row[1], config->axisCosine, axisRoll, axisTurnRoll);
    VEC_ScaleAssign(&self->axis, config->axisScale);
    self->unk_2C = 1.0f;
    VEC_Scale(&self->velocity, &heading, speed);
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&self->matrix.row[0], &self->matrix.row[1], &heading,
        &axes->row[1], &axes->row[0]);
    VEC_Copy(&self->matrix.row[2], &heading);
    VEC_Copy(&self->position, &self->home);
    VEC_Copy(&self->start, &self->home);
    self->time = 25.0f;
    self->unk_3C = 0;
    GCSENEMY_WiggleMotorReset__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfig(
        GCSENEMY_MotorSetActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_v(
            &self->motor, GCSENEMY_WiggleMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf),
        &config->wiggle);
    self->fade = 1.0f;
}
