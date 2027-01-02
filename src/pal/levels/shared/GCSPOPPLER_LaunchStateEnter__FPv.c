/* GCSPOPPLER_LaunchStateEnter__FPv -- 724 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the launch of a popper: picks a random launch direction and speed and
 * a random spin axis, faces the actor along the launch and sets it wiggling.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

struct GCSENEMY_MotorInstanceData;
struct GCSENEMY_WiggleMotorInstanceData;

typedef void (*MotorUpdate)(MATRIX43 *matrix, struct GCSENEMY_MotorInstanceData *data, float dt);

typedef struct GCSENEMY_Motor {
    int words[68];
} GCSENEMY_Motor;

typedef struct GCSENEMY_WiggleMotorConfig {
    char pad_00[0x2C];
} GCSENEMY_WiggleMotorConfig;

typedef struct GCSPOPPLER_Config {
    char pad_000[0x20];
    float launchMinCosine;                  /* 0x020 */
    float launchSpeedMin;                   /* 0x024 */
    float launchSpeedMax;                   /* 0x028 */
    float spinMinCosine;                    /* 0x02C */
    float spinSpeed;                        /* 0x030 */
    char pad_034[0xE0];
    GCSENEMY_WiggleMotorConfig wiggle;      /* 0x114 */
} GCSPOPPLER_Config;

typedef struct GCSPOPPLER_Actor {
    char pad_000[8];
    VEC3 start;                             /* 0x008 */
    VEC3 velocity;                          /* 0x014 */
    VEC3 spin;                              /* 0x020 */
    float field_2C;                         /* 0x02C */
    char pad_030[8];
    float field_38;                         /* 0x038 */
    unsigned char field_3C;                 /* 0x03C */
    char pad_03D[0x2F];
    VEC3 field_6C;                          /* 0x06C */
    char pad_078[4];
    MATRIX43 matrix;                        /* 0x07C */
    char pad_0AC[0x64];
    GCSENEMY_Motor motor;                   /* 0x110 */
    VEC3 home;                              /* 0x220 */
    VEC3 field_22C;                         /* 0x22C */
    char pad_238[0x1C];
    const GCSPOPPLER_Config *config;        /* 0x254 */
    char pad_258[0x74];
    float fade;                             /* 0x2CC */
} GCSPOPPLER_Actor;

extern MATRIX43 D_L24_003A3078;

extern int rand(void);
extern void MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(VEC3 *dst, const VEC3 *axis, float cosine, float turn);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up, const VEC3 *forward,
    const VEC3 *worldUp, const VEC3 *alternate);
extern void GCSENEMY_WiggleMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(
    MATRIX43 *matrix, struct GCSENEMY_MotorInstanceData *data, float dt);
extern struct GCSENEMY_WiggleMotorInstanceData *
GCSENEMY_MotorSetActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_v(
    GCSENEMY_Motor *motor, MotorUpdate update);
extern void GCSENEMY_WiggleMotorReset__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfig(
    struct GCSENEMY_WiggleMotorInstanceData *data, const GCSENEMY_WiggleMotorConfig *config);

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VEC_AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void VEC_Scale(VEC3 *out, float scale, const VEC3 *in)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void VEC_ScaleBy(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

/* Maps a value of rand() to a range. */
static __inline__ float RandomRange(float from, float to, float random)
{
    return from + (to - from) * (random * 4.656613e-10f);
}

/* Maps a value of rand() to an angle between -pi and pi. */
static __inline__ float RandomAngle(float random)
{
    return random * (6.2831855f * 4.656613e-10f) - 3.1415927f;
}

/* Picks a direction inside a cone around an axis from two values of rand(). */
static __inline__ void RandomDirection(VEC3 *out, const VEC3 *axis, float minCosine,
    float cosineRandom, float turnRandom)
{
    float cosine = RandomRange(minCosine, 1.0f, cosineRandom);
    float turn = RandomAngle(turnRandom);

    MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(out, axis, cosine, turn);
}

void GCSPOPPLER_LaunchStateEnter__FPv(void *object)
{
    GCSPOPPLER_Actor *self = (GCSPOPPLER_Actor *)object;
    const MATRIX43 *world = &D_L24_003A3078;
    const GCSPOPPLER_Config *config = self->config;
    float cosineRandom = rand();
    float turnRandom = rand();
    float speedRandom = rand();
    float spinCosineRandom = rand();
    float spinTurnRandom = rand();
    float speed;
    VEC3 direction;

    VEC_AddScaled(&self->field_22C, &self->field_22C, &self->field_6C, -0.5f);
    RandomDirection(&direction, &self->matrix.row[2], config->launchMinCosine, cosineRandom, turnRandom);
    speed = RandomRange(config->launchSpeedMin, config->launchSpeedMax, speedRandom);
    RandomDirection(&self->spin, &world->row[1], config->spinMinCosine, spinCosineRandom, spinTurnRandom);
    VEC_ScaleBy(&self->spin, config->spinSpeed);
    self->field_2C = 1.0f;
    VEC_Scale(&self->velocity, speed, &direction);
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&self->matrix.row[0], &self->matrix.row[1], &direction,
        &world->row[1], &world->row[0]);
    VEC_Copy(&self->matrix.row[2], &direction);
    VEC_Copy(&self->matrix.row[3], &self->home);
    VEC_Copy(&self->start, &self->home);
    self->field_38 = 25.0f;
    self->field_3C = 0;
    GCSENEMY_WiggleMotorReset__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfig(
        GCSENEMY_MotorSetActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_v(
            &self->motor, GCSENEMY_WiggleMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf),
        &config->wiggle);
    self->fade = 1.0f;
}
