/* GCSBOMBER_AppearStateEnter__FPv -- 1272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the leap with which a bomber appears. It moves the landing point by
 * half of a stored offset, turns the bomber toward it, resets its wiggle motor
 * and builds a frame of the leap from the path and the world axes. From the apex height of the
 * setup it computes the rise speed, the duration of the arc, the launch
 * velocity and the gravity vector, and it resets the timers of the arc.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_101F30.cc.
 */

struct Vec3 {
    union {
        struct {
            float x, y, z;
        };
        float v[3];
    };
};

typedef struct {
    Vec3 axis[3];
} Matrix33;

typedef struct {
    Vec3 axis[3];
    Vec3 pos;
} Matrix43;

typedef struct {
    char pad_00[0x0C];
    float apex_0C;
    float landing_10;
    char pad_14[0xB0];
    char leap_C4[4];
} Setup;

typedef struct {
    char pad_000[8];
    Vec3 path_008;
    float time_014;
    Vec3 velocity_018;
    Vec3 gravity_024;
    float duration_030;
    char blend_034[8];
    float rate_03C;
    Vec3 spin_040;
    char pad_04C[4];
    Vec3 back_050;
    char pad_05C[4];
    float turn_060[9];
    Vec3 origin_084;
    char pad_090[0x64];
    char queue_0F4[0x110];
    Vec3 start_204;
    Vec3 end_210;
    char pad_21C[0x20];
    Setup *setup_23C;
    char pad_240[0x214];
    float scale_454;
} Bomber;

struct Transform;
struct State;

extern "C" {
extern Matrix33 D_L24_003A3078;

extern float sqrtf(float x);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(Vec3 *right, Vec3 *up, Vec3 *dir, const Vec3 *world_up, const Vec3 *fallback);
extern void VEC_CopyMat__FP7MATRIX3PC7MATRIX3(float *out, Matrix33 *m);
extern void *GCSENEMY_MotorSetActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_v(void *queue, void *key);
extern void GCSENEMY_WiggleMotorReset__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfig(void *entry, void *setup);
extern void GCSENEMY_WiggleMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(Transform *out, State *state, float scale);
extern void VEC_MulInvertMat4x3Vec3__FP4VEC3PC8MATRIX43PC4VEC319HintOrthonormalEnum(Vec3 *out, Matrix43 *m, Vec3 *p, int flag);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(Vec3 *out, Matrix43 *m, Vec3 *v);
extern void MU_EstParabolaInterpolatorReset__FP26MU_EstParabolaInterpolator(void *blend);
void GCSBOMBER_AppearStateEnter__FPv(Bomber *g);
}

static __inline__ const Matrix33 *Identity(void)
{
    return &D_L24_003A3078;
}

static __inline__ void AddScaled3(Vec3 *d, const Vec3 *a, const Vec3 *b, float s)
{
    d->x = a->x + b->x * s;
    d->y = a->y + b->y * s;
    d->z = a->z + b->z * s;
}

static __inline__ void Sub3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Copy3(Vec3 *d, const Vec3 *a)
{
    d->x = a->x;
    d->y = a->y;
    d->z = a->z;
}

static __inline__ void Neg3(Vec3 *d, const Vec3 *a)
{
    d->x = -a->x;
    d->y = -a->y;
    d->z = -a->z;
}

static __inline__ void Cross3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;

    d->x = x;
    d->y = y;
    d->z = z;
}

static __inline__ void SetZero3(Vec3 *d)
{
    d->x = 0.0f;
    d->y = 0.0f;
    d->z = 0.0f;
}

static __inline__ void SafeNormalize(Vec3 *out, const Vec3 *v, const Vec3 *fallback)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (squared < 9.5367431640625e-07f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
    } else {
        float inverse = 1.0f / sqrtf(squared);

        out->x = inverse * v->x;
        out->y = inverse * v->y;
        out->z = inverse * v->z;
    }
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

/* Speed that reaches the apex from the given height under unit gravity. */
static __inline__ float RiseSpeed(float apex, float height)
{
    if (apex < height) {
        return 0.0f;
    }
    return Sqrt(2.0f * (apex - height));
}

static __inline__ void Face(Matrix33 *m, Vec3 *dir, const Vec3 *v)
{
    const Matrix33 *world = &D_L24_003A3078;

    SafeNormalize(dir, v, &world->axis[2]);
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&m->axis[0], &m->axis[1], dir, &world->axis[1], &world->axis[0]);
    Copy3(&m->axis[2], dir);
}

void GCSBOMBER_AppearStateEnter__FPv(Bomber *g)
{
    Setup *setup = g->setup_23C;
    Vec3 path;
    Vec3 dir;
    Matrix33 facing;
    Matrix43 arc;
    Vec3 offset;
    Vec3 local;
    float height;
    float distance;
    float lift;
    float duration;
    float speed;

    AddScaled3(&g->end_210, &g->end_210, &g->back_050, -0.5f);
    Sub3(&path, &g->end_210, &g->start_204);
    Face(&facing, &dir, &path);
    g->path_008 = path;
    VEC_CopyMat__FP7MATRIX3PC7MATRIX3(g->turn_060, &facing);
    Copy3(&g->origin_084, &g->start_204);
    GCSENEMY_WiggleMotorReset__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfig(GCSENEMY_MotorSetActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_v(g->queue_0F4, (void *)GCSENEMY_WiggleMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf), setup->leap_C4);
    g->scale_454 = 1.0f;
    {
        const Matrix33 *world = Identity();

        arc.axis[1] = world->axis[2];
        Sub3(&offset, &g->end_210, &g->start_204);
        Cross3(&arc.axis[2], &offset, &arc.axis[1]);
        SafeNormalize(&arc.axis[2], &arc.axis[2], &world->axis[1]);
        Cross3(&arc.axis[0], &arc.axis[1], &arc.axis[2]);
        arc.pos = g->end_210;
    }
    VEC_MulInvertMat4x3Vec3__FP4VEC3PC8MATRIX43PC4VEC319HintOrthonormalEnum(&local, &arc, &g->start_204, 0);
    distance = local.x;
    height = local.y;
    lift = RiseSpeed(setup->apex_0C, height);
    duration = lift + Sqrt(lift * lift + 2.0f * height);
    speed = -distance / duration;
    Vec3 launch = { { { speed, lift, 0.0f } } };
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&g->velocity_018, &arc, &launch);
    Neg3(&g->gravity_024, &arc.axis[1]);
    g->duration_030 = duration;
    MU_EstParabolaInterpolatorReset__FP26MU_EstParabolaInterpolator(g->blend_034);
    g->rate_03C = 1.0f / setup->landing_10;
    SetZero3(&g->spin_040);
    g->time_014 = 0.0f;
}
