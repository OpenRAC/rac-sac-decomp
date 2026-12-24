/* GCSTRAWLER_AppearStateEnter__FPv -- 756 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the flight of a trawler from its start point to its goal: plans the
 * speed curve from the configured speed and acceleration, faces the trawler
 * along the path, starts its wiggle motor and switches its turret on.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10EFC0.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    VEC3 left;
    VEC3 up;
    VEC3 forward;
} MATRIX3;

typedef struct {
    char pad_00[0x10];
    float speed;            /* 0x10 */
    float acceleration;     /* 0x14 */
    char pad_18[0x44];
    int turret[29];         /* 0x5C */
    char motor[4];          /* 0xD0 */
} GCSTRAWLER_Config;

typedef struct {
    char pad_00[0xC];
    float time;             /* 0x0C */
    float rate;             /* 0x10 */
    float split;            /* 0x14 */
    float invSplit;         /* 0x18 */
    float invRest;          /* 0x1C */
    VEC3 delta;             /* 0x20 */
    unsigned char done;     /* 0x2C */
    char pad_2D[3];
    float bias;             /* 0x30 */
    float scale;            /* 0x34 */
    char pad_38[0x74];
    MATRIX3 basis;          /* 0xAC */
    VEC3 origin;            /* 0xD0 */
    char pad_DC[0x90];
    char motor[0x110];      /* 0x16C */
    VEC3 start;             /* 0x27C */
    VEC3 goal;              /* 0x288 */
    char pad_294[0x20];
    char turret[0x90];      /* 0x2B4 */
    GCSTRAWLER_Config *config; /* 0x344 */
    char pad_348[0x130];
    float alpha;            /* 0x478 */
} GCSTRAWLER_Actor;

extern MATRIX3 D_L24_003A3078;

extern float sqrtf(float x);
extern void MU_FitSCurveTail__FPfN20fff(float *ramp, float *time, float *split, float distance, float speed, float acceleration);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up, const VEC3 *forward, const VEC3 *reference, const VEC3 *alternate);
extern void VEC_CopyMat__FP7MATRIX3PC7MATRIX3(MATRIX3 *out, const MATRIX3 *m);
extern void GCSENEMY_WiggleMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(void *out, void *data, float scale);
extern void *GCSENEMY_MotorSetActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_v(char *motor, void (*update)(void *out, void *data, float scale));
extern void GCSENEMY_WiggleMotorReset__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfig(void *data, const char *config);
extern void GCSENEMY_TurretSpaz__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigb(char *turret, const int *config, int enable);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern void GCSENEMY_TurretActivate__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigff(char *turret, const int *config, float delay, float coefficient);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (square < 9.5367431640625e-07f) {
        Set(out, fallback->x, fallback->y, fallback->z);
    } else {
        float inv = 1.0f / sqrtf(square);

        Set(out, inv * v->x, inv * v->y, inv * v->z);
    }
}

static __inline__ void LookAlong(MATRIX3 *m, VEC3 *forward, MATRIX3 *world)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&m->left, &m->up, forward, &world->up, &world->left);
}

static __inline__ void Ease(float *scale, float *bias, float t)
{
    float k = 1.0f / (1.0f - t);

    *scale = k;
    *bias = -t * k;
}

void GCSTRAWLER_AppearStateEnter__FPv(void *actor)
{
    GCSTRAWLER_Actor *self = actor;
    GCSTRAWLER_Config *config;
    VEC3 delta;
    VEC3 direction;
    MATRIX3 basis;
    float ramp;
    float time;
    float split;
    float rate;
    float scale;
    float bias;
    float speed;
    float acceleration;
    float distance;
    MATRIX3 *world = &D_L24_003A3078;

    config = self->config;
    Sub(&delta, &self->goal, &self->start);
    NormalizeOr(&direction, &delta, &world->forward);
    speed = config->speed;
    acceleration = config->acceleration;
    distance = Length(&delta);
    MU_FitSCurveTail__FPfN20fff(&ramp, &time, &split, distance, speed, acceleration);
    rate = 1.0f / time;
    Ease(&scale, &bias, ramp * rate);
    LookAlong(&basis, &direction, world);
    Set(&basis.forward, direction.x, direction.y, direction.z);
    self->invSplit = 1.0f / split;
    self->rate = rate;
    self->split = split;
    self->time = 0.0f;
    self->invRest = 1.0f / (2.0f - split);
    self->delta = delta;
    self->bias = bias;
    self->scale = scale;
    self->done = 0;
    VEC_CopyMat__FP7MATRIX3PC7MATRIX3(&self->basis, &basis);
    Copy(&self->origin, &self->start);
    GCSENEMY_WiggleMotorReset__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfig(
        GCSENEMY_MotorSetActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_v(
            self->motor, GCSENEMY_WiggleMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf),
        config->motor);
    GCSENEMY_TurretSpaz__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigb(self->turret, self->config->turret, 1);
    GCSENEMY_TurretActivate__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigff(
        self->turret, self->config->turret, 0.0f, MobyUtil_GetEnemyAttackDelayCoefficient__Fv());
    self->alpha = 1.0f;
}
