/* GCSCORVETTE_AppearStateEnter__FPv -- 764 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the corvette's entrance: works out the timing of the straight path
 * between its two points, aims it along the path, starts the wiggle motor and
 * switches the turrets on.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_107050.c.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
} Mat3;

typedef struct {
    char pad_00[0xC];
    float speed_0C;
    float acceleration_10;
    float pitch_14;
    char pad_18[0x110 - 0x18];
    char wiggle_110[4];
} Config;

typedef struct {
    char pad_00[0xC];
    float progress_0C;
    float step_10;
    float ease_14;
    float inverse_ease_18;
    float inverse_rest_1C;
    Vec3 path_20;
    unsigned char done_2C;
    char pad_2D[3];
    float offset_30;
    float scale_34;
    char pad_38[4];
    Mat3 rotation_3C;
    Vec3 position_60;
    char pad_6C[0x12C - 0x6C];
    char motor_12C[0x23C - 0x12C];
    Vec3 start_23C;
    Vec3 end_248;
    char pad_254[0x430 - 0x254];
    Config *config_430;
    char pad_434[0x5CC - 0x434];
    float spin_5CC;
} Corvette;

extern Mat3 D_L24_003A3078;

extern float sqrtf(float x);
extern void MU_FitSCurveTail__FPfN20fff(float *ramp, float *time, float *ease, float distance, float speed, float acceleration);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *alternate);
extern void VEC_CopyMat__FP7MATRIX3PC7MATRIX3(Mat3 *dst, Mat3 *src);
extern void GCSCORVETTE_LookAt__FP17GCSCORVETTE_ActorPC4VEC3fff(Corvette *o, const Vec3 *dir, float yaw, float yaw_limit, float pitch_limit);
extern void GCSCORVETTE_LookSnap__FP17GCSCORVETTE_Actor(Corvette *o);
extern int *GCSENEMY_MotorSetActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_v(char *motor, void (*callback)(void *out, void *entry, float scale));
extern void GCSENEMY_WiggleMotorReset__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfig(int *entry, char *wiggle);
extern void GCSENEMY_WiggleMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(void *out, void *entry, float scale);
extern void GCSCORVETTE_SetActiveTurrets__FP17GCSCORVETTE_Actoriff(Corvette *o, int mask, float start, float end);

static __inline__ void Sub(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Copy(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Scale(Vec3 *d, float s, Vec3 *v)
{
    d->x = s * v->x;
    d->y = s * v->y;
    d->z = s * v->z;
}

static __inline__ float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Normalize(Vec3 *d, Vec3 *v, Vec3 *fallback)
{
    float sq;
    float inv;

    sq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (sq < 9.5367431640625e-07f) {
        Copy(d, fallback);
    } else {
        inv = 1.0f / sqrtf(sq);
        Scale(d, inv, v);
    }
}

static __inline__ void MakeRotation(Mat3 *m, Vec3 *dir, Mat3 *axes)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&m->right, &m->up, dir, &axes->up, &axes->right);
}

void GCSCORVETTE_AppearStateEnter__FPv(Corvette *o)
{
    Config *config;
    Vec3 path;
    Vec3 dir;
    Mat3 m;
    float ramp;
    float time;
    float ease;
    float step;
    float part;
    float scale;
    float offset;
    float speed;
    float acceleration;
    float distance;
    Mat3 *axes = &D_L24_003A3078;

    config = o->config_430;
    Sub(&path, &o->end_248, &o->start_23C);
    Normalize(&dir, &path, &axes->forward);
    speed = config->speed_0C;
    acceleration = config->acceleration_10;
    distance = Length(&path);
    MU_FitSCurveTail__FPfN20fff(&ramp, &time, &ease, distance, speed, acceleration);
    step = 1.0f / time;
    part = ramp * step;
    scale = 1.0f / (1.0f - part);
    offset = -part * scale;
    MakeRotation(&m, &dir, axes);
    Copy(&m.forward, &dir);
    o->inverse_ease_18 = 1.0f / ease;
    o->step_10 = step;
    o->progress_0C = 0.0f;
    o->ease_14 = ease;
    o->inverse_rest_1C = 1.0f / (2.0f - ease);
    o->path_20 = path;
    o->offset_30 = offset;
    o->scale_34 = scale;
    o->done_2C = 0;
    VEC_CopyMat__FP7MATRIX3PC7MATRIX3(&o->rotation_3C, &m);
    Copy(&o->position_60, &o->start_23C);
    GCSCORVETTE_LookAt__FP17GCSCORVETTE_ActorPC4VEC3fff(o, &dir, 0.0f, 3.1415927f, config->pitch_14);
    GCSCORVETTE_LookSnap__FP17GCSCORVETTE_Actor(o);
    GCSENEMY_WiggleMotorReset__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfig(GCSENEMY_MotorSetActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_v(o->motor_12C, GCSENEMY_WiggleMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf), config->wiggle_110);
    GCSCORVETTE_SetActiveTurrets__FP17GCSCORVETTE_Actoriff(o, 0x3C, 0.0f, 1.0f);
    o->spin_5CC = 1.0f;
}
