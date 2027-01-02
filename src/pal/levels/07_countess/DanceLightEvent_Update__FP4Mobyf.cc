/* DanceLightEvent_Update__FP4Mobyf -- 7636 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the light event of the Countess dance. A lamp first swings towards one point after another
 * below and around it, at an angle that follows the timer and at a random distance. Then the timed
 * button section starts and splinters fall around the player. The result of the section chooses where a
 * new lamp falls and who sees stars when it breaks: the Countess for result 0, the player for result 1,
 * who also loses health. From the button section on, the matrix of the event itself is the camera.
 *
 * As in the retail code, zero is added to the angle of the swing; the heights of the copied matrix and
 * of the copied positions are overwritten before they are read; the fourth component of a copied
 * position is never read; and the fourth components of the aligned matrix rows and of the scale
 * measured from them are copied without ever being set.
 *
 * C++ source: the temporary vectors and the matrix of a block give their stack back at its end, and
 * later steps use it again.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
    return r;
}

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

/* A vector of the engine: four floats in one quadword. */
typedef union AVec3 {
    u128 q;
    struct { float x, y, z; } v;
} AVec3;

typedef struct AMtx { AVec3 row[4]; } AMtx;

typedef struct ApeGeomDef {
    char pad_00[0x60];
    unsigned int hash;                  /* 0x60 */
} ApeGeomDef;

typedef struct ObjectColor {
    unsigned char c[4];
} ObjectColor;

typedef struct ApeObj {
    char pad_00[0x10];
    AMtx mtx;                           /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                        /* 0x90 */
    unsigned long long unk_A0_0 : 34;   /* 0xA0 */
    unsigned long long scaled : 1;
    unsigned long long unk_A0_35 : 6;
    unsigned long long opacity : 8;
    unsigned long long unk_A0_49 : 15;
    char pad_A8[0x24];
    ApeGeomDef *def;                    /* 0xCC */
    char pad_D0[0x48];
    unsigned int hiddenParts;           /* 0x118 */
    char pad_11C[0x14];
    ObjectColor color;                  /* 0x130 */
} ApeObj;

extern "C" {
extern const AVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *object);
extern AVec3 *__aml__5AVec3f(AVec3 *v, float s);
}

static __inline__ AVec3 *Row(AMtx *m, int index)
{
    return &m->row[index];
}

static __inline__ void SetVec(AVec3 *a, const VEC4 *b)
{
    float x = b->x;
    float y = b->y;
    float z = b->z;

    a->v.x = x;
    a->v.y = y;
    a->v.z = z;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *m)
{
    out->row[2].x = m->row[2].x;
    out->row[2].y = m->row[2].y;
    out->row[2].z = m->row[2].z;
    out->row[2].w = m->row[2].w;
    out->row[0].x = m->row[0].x;
    out->row[0].y = m->row[0].y;
    out->row[0].z = m->row[0].z;
    out->row[0].w = m->row[0].w;
    out->row[1].x = m->row[1].x;
    out->row[1].y = m->row[1].y;
    out->row[1].z = m->row[1].z;
    out->row[1].w = m->row[1].w;
    out->row[3].x = m->row[3].x;
    out->row[3].y = m->row[3].y;
    out->row[3].z = m->row[3].z;
    out->row[3].w = m->row[3].w;
}

static __inline__ void CopyVec(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

/* The bool a comparison builds up: a single byte. */
typedef struct Bool {
    unsigned char value;                /* 0x00 */
} Bool;

static __inline__ unsigned char IsNear(float a, float b, float epsilon)
{
    if (!(EeAbs(a - b) < epsilon))
        return 0;
    return 1;
}

static __inline__ int IsEqual(const AVec3 *a, const AVec3 *b, float epsilon)
{
    Bool equal;

    equal.value = 0;
    if (IsNear(a->v.x, b->v.x, epsilon) && IsNear(a->v.y, b->v.y, epsilon)
        && IsNear(a->v.z, b->v.z, epsilon))
        equal.value = 1;
    return equal.value;
}

static __inline__ void SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    object->scaled = !IsEqual(&object->scale, &_10AVec3Const$ONE, 0.00001f);
    Dirty__6ApeObj(object);
}

static __inline__ void CopyMtx(AMtx *dst, const AMtx *src)
{
    u128 r0 = src->row[0].q;
    u128 r1 = src->row[1].q;
    u128 r2 = src->row[2].q;
    u128 r3 = src->row[3].q;

    dst->row[0].q = r0;
    dst->row[1].q = r1;
    dst->row[2].q = r2;
    dst->row[3].q = r3;
}

static __inline__ void SetMatrix(ApeObj *object, const AMtx *m)
{
    CopyMtx(&object->mtx, m);
    Dirty__6ApeObj(object);
}

static __inline__ void ToAMtx(AMtx *out, const MATRIX4 *m)
{
    AMtx t;

    SetVec(Row(&t, 0), &m->row[0]);
    SetVec(Row(&t, 1), &m->row[1]);
    SetVec(Row(&t, 2), &m->row[2]);
    SetVec(Row(&t, 3), &m->row[3]);
    CopyMtx(out, &t);
}

/* Places a render object by a matrix whose axes may carry a scale. */
static __inline__ void SetObjectMatrix(ApeObj *object, const MATRIX4 *matrix)
{
    AVec3 scale;
    AMtx m;
    int scaled;

    if (object == 0)
        return;
    ToAMtx(&m, matrix);
    scaled = 0;
    scale.v.x = Dot(Row(&m, 0), Row(&m, 0));
    scale.v.y = Dot(Row(&m, 1), Row(&m, 1));
    scale.v.z = Dot(Row(&m, 2), Row(&m, 2));
    if (EeAbs(scale.v.x - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.x = EeSqrt(scale.v.x);
        Normalize(Row(&m, 0));
    }
    if (EeAbs(scale.v.y - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.y = EeSqrt(scale.v.y);
        Normalize(Row(&m, 1));
    }
    if (EeAbs(scale.v.z - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.z = EeSqrt(scale.v.z);
        Normalize(Row(&m, 2));
    }
    if (scaled) {
        SetScale(object, &scale);
    } else if (object->def->hash == 0x6B11F90E) {
        SetScale(object, &_10AVec3Const$ONE);
    }
    SetMatrix(object, &m);
}

struct Moby;

typedef struct Range {
    float min;                          /* 0x00 */
    float max;                          /* 0x04 */
} Range;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct SoundHandle {
    unsigned int id;                    /* 0x00 */
} SoundHandle;

typedef struct LightEventParams {
    struct Moby *trigger;               /* 0x00 */
    struct Moby *controller;            /* 0x04 */
    char pad_08[8];
    void *camera;                       /* 0x10 */
    struct Moby *lamp;                  /* 0x14 */
} LightEventParams;

typedef struct LightEventState {
    struct Moby *light;                 /* 0x00 */
    float speed;                        /* 0x04 */
    float progress;                     /* 0x08 */
    VEC3 direction;                     /* 0x0C */
    VEC3 velocity;                      /* 0x18 */
    SoundHandle sound;                  /* 0x24 */
} LightEventState;

typedef struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
    char pad_40[5];
    unsigned char mode;                 /* 0x45 */
    unsigned char phase;                /* 0x46 */
    char pad_47[5];
    ApeObj *object;                     /* 0x4C */
    char pad_50[4];
    LightEventParams *params;           /* 0x54 */
    LightEventState *state;             /* 0x58 */
    char pad_5C[8];
    int flags;                          /* 0x64 */
    char pad_68[8];
    float timer;                        /* 0x70 */
} Moby;

typedef struct PLAYER {
    MATRIX4 matrix;                     /* 0x000 */
    char pad_040[0x220];
    Moby *moby;                         /* 0x260 */
    char pad_264[0x14];
    float maxHealth;                    /* 0x278 */
} PLAYER;

typedef struct TimedButtonControllerSectionInfo {
    int startFrame;                     /* 0x00 */
    char pad_04[0x14];
    float damage;                       /* 0x18 */
} TimedButtonControllerSectionInfo;

typedef MATRIX4 *(*CameraUpdateFunc)(float *pos, float *target, int id, void *context);

#define POS(moby) ((VEC3 *)&(moby)->matrix.row[3])

extern "C" {
extern PLAYER *g_pActivePlayer;
extern unsigned int g_frameCount;
extern const SoundHandle G_invalidSoundHandle;
extern const VEC3 G_DownVector;
extern const VEC3 G_LeftVector;
extern const VEC3 G_UpVector;
extern const VEC2 D_L07_00298EE0;
extern const VEC2 D_L07_00298EE8;
extern const Range D_L07_00298EF0;
extern const Range D_L07_00298EF8;
extern const TimedButtonControllerSectionInfo D_L07_00298F00;
extern const char D_L07_00297BD0[];
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern float floorf(float x);
extern void GU_AccelDescel__FPffT0fff(float *value, float target, float *velocity, float accel, float decel, float max);
extern Moby *Countess_GetInstance__Fv(void);
extern void Countess_SetMat__FP7MATRIX4i(const MATRIX4 *matrix, int anim);
extern int Lvl03DanceController_CanActivate__FP4MobyT0(Moby *controller, Moby *trigger);
extern int Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(Moby *controller, const TimedButtonControllerSectionInfo *info, const void *input, unsigned char count);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *controller);
extern MATRIX4 *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *pos, float *target, int id, void *context);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, CameraUpdateFunc func, void *context);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern void DanceLightShard_Spawn__FPC4VEC3(const VEC3 *pos);
extern void DanceLightEvent_UpdateLight__FP4MobyPfb(Moby *light, float *speed, int onPlayer);
extern Moby *ShrapnelMoby_Spawn__FPC7MATRIX4Ui(const MATRIX4 *matrix, unsigned int type);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source, int force);
}

static __inline__ int IsActive(const Moby *moby)
{
    return moby->flags & 1;
}

static __inline__ Bool Controller_IsPlaying(const Moby *controller)
{
    Bool playing;

    playing.value = IsActive(controller) && controller->mode >= 3;
    return playing;
}

static __inline__ int IsInMode(const Moby *moby, int mode)
{
    return moby->mode == mode;
}

static __inline__ float Random01(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * Random01();
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.159154937f + 0.5f) * 6.28318548f;
}

/* The unit vector at an angle from the z axis. */
static __inline__ void AngleToVec2(VEC2 *out, float angle)
{
    float cosine;
    float sine;

    angle = WrapAngle(angle);
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    out->x = sine;
    out->y = cosine;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float LengthSq(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Normalize3(VEC3 *v)
{
    float lengthSq = LengthSq(v);

    if (!(lengthSq < 9.5367431640625e-07f)) {
        float scale = 1.0f / sqrtf(lengthSq);

        v->x = v->x * scale;
        v->y = v->y * scale;
        v->z = v->z * scale;
    }
}

/* Completes a matrix from its third row and a vector that is not parallel to it. */
static __inline__ void BuildAxes(MATRIX4 *m, const VEC3 *up)
{
    Cross((VEC3 *)&m->row[0], up, (const VEC3 *)&m->row[2]);
    m->row[0].w = 0.0f;
    Normalize3((VEC3 *)&m->row[0]);
    Cross((VEC3 *)&m->row[1], (const VEC3 *)&m->row[2], (const VEC3 *)&m->row[0]);
    m->row[1].w = 0.0f;
}

/* Turns a matrix towards a point. */
static __inline__ void LookAt(MATRIX4 *m, const VEC3 *target, const VEC3 *up)
{
    Sub((VEC3 *)&m->row[2], target, (const VEC3 *)&m->row[3]);
    Normalize3((VEC3 *)&m->row[2]);
    m->row[2].w = 0.0f;
    BuildAxes(m, up);
}

/* Moves a vector towards another one, faster at first and slower at the end. */
static __inline__ void Approach(VEC3 *v, const VEC3 *target, VEC3 *velocity, float accel, float decel, float max)
{
    GU_AccelDescel__FPffT0fff(&v->x, target->x, &velocity->x, accel, decel, max);
    GU_AccelDescel__FPffT0fff(&v->y, target->y, &velocity->y, accel, decel, max);
    GU_AccelDescel__FPffT0fff(&v->z, target->z, &velocity->z, accel, decel, max);
}

/* A point in the horizontal plane around another one. */
static __inline__ void AroundXZ(VEC3 *out, const VEC3 *center, const VEC2 *direction, float radius)
{
    out->x = center->x + direction->x * radius;
    out->z = center->z + direction->y * radius;
}

static __inline__ void SetXZ(VEC4 *out, float x, float z)
{
    out->x = x;
    out->z = z;
}

static __inline__ void AddXZ(VEC3 *out, const VEC3 *a)
{
    out->x += a->x;
    out->z += a->z;
}

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void UpdateRenderMatrix(Moby *moby)
{
    SetObjectMatrix(moby->object, &moby->matrix);
}

extern "C" void DanceLightEvent_Update__FP4Mobyf(Moby *self, float dt)
{
    LightEventParams *params = self->params;
    LightEventState *state = self->state;
    Moby *controller = params->controller;
    PLAYER *player = g_pActivePlayer;

    /* The retail code also asks for the Countess and does not use the answer. */
    Countess_GetInstance__Fv();
    switch (self->mode) {
    case 0:
        if (Lvl03DanceController_CanActivate__FP4MobyT0(controller, params->trigger)) {
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->camera);
            self->mode = 2;
            self->timer = 0.0f;
            self->phase = 0;
            state->speed = 1.0f / (RandomFloat(D_L07_00298EF8.min, D_L07_00298EF8.max) * 25.0f);
            state->progress = 1.0f;
            CopyVec(&state->velocity, &G_DownVector);
            state->sound.id = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(
                0x6DBE0EA3, 0x81A25BBE, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        }
        break;
    case 2:
        if (self->phase == 0) {
            Moby *lamp = params->lamp;

            state->progress += state->speed;
            if (state->progress >= 1.0f) {
                VEC2 aim;
                VEC3 target;
                float radius;

                AngleToVec2(&aim, self->timer * 0.25f * 600.14f + 0.0f);
                radius = RandomFloat(D_L07_00298EF0.min, D_L07_00298EF0.max);
                AroundXZ(&target, POS(lamp), &aim, radius);
                target.y = POS(lamp)->y - 1.0f;
                Sub(&state->direction, &target, POS(lamp));
                state->progress = 0.0f;
                state->speed = 1.0f / (RandomFloat(D_L07_00298EF8.min, D_L07_00298EF8.max) * 25.0f);
            }
            Approach((VEC3 *)&lamp->matrix.row[2], &state->direction, &state->velocity, 0.1f, 0.4f, 1000.0f);
            Normalize3((VEC3 *)&lamp->matrix.row[2]);
            BuildAxes(&lamp->matrix, &G_LeftVector);
            UpdateRenderMatrix(params->lamp);
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 4.0f) {
                if (SOUND_IsHandleValid__FUi(state->sound.id)) {
                    SOUND_StopPositionalSound__FUib(state->sound.id, 1);
                    state->sound = G_invalidSoundHandle;
                }
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                    0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
                Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(
                    controller, &D_L07_00298F00, D_L07_00297BD0, 9);
                Countess_SetMat__FP7MATRIX4i(&controller->matrix, D_L07_00298F00.startFrame - 79);
                Countess_SetMat__FP7MATRIX4i(&controller->matrix, -1);
                self->timer = 0.0f;
                self->phase = 2;
            } else {
                break;
            }
        } else if (self->phase == 2) {
            Bool playing = Controller_IsPlaying(controller);

            if (playing.value) {
                self->timer = 0.0f;
                self->phase = 3;
            }
        } else if (self->phase == 3) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 2.0f && (g_frameCount & 7) == 0) {
                VEC3 pos;
                float angle = Random01() * 2.0f * 3.14159274f;
                float radius;

                pos.x = cosf(angle);
                pos.z = sinf(angle);
                radius = RandomFloat(0.5f, 1.0f);
                pos.x *= radius;
                pos.z *= radius;
                AddXZ(&pos, POS(player));
                pos.y = 5.0f;
                DanceLightShard_Spawn__FPC4VEC3(&pos);
            }
        }
        {
            MATRIX4 matrix;

            LookAt(&self->matrix, POS(player), &G_UpVector);
            CopyMatrix(&matrix, &player->matrix);
            matrix.row[3].y = 5.0f;
            if (IsInMode(controller, 5)) {
                int result = TimedButtonController_DidPlayerSucceed__FP4Moby(controller);

                if (result == 0) {
                    state->speed = 2.0f * (1.0f / 25.0f);
                    SetXZ(&matrix.row[3], D_L07_00298EE0.x, D_L07_00298EE0.y);
                    self->mode = 3;
                    self->phase = 0;
                    self->timer = 0.0f;
                } else if (result == 1) {
                    state->speed = 0.0f;
                    SetXZ(&matrix.row[3], D_L07_00298EE8.x, D_L07_00298EE8.y);
                    self->mode = 4;
                    self->phase = 0;
                    self->timer = 0.0f;
                }
                state->light = ShrapnelMoby_Spawn__FPC7MATRIX4Ui(&matrix, 0xA076FC8C);
            }
        }
        break;
    case 3:
        DanceLightEvent_UpdateLight__FP4MobyPfb(state->light, &state->speed, 0);
        if (state->light->flags & 1) {
            VEC4 pos;

            CopyVec4(&pos, &player->matrix.row[3]);
            pos.y = state->light->matrix.row[3].y * 0.5f;
            LookAt(&self->matrix, (const VEC3 *)&pos, &G_UpVector);
        }
        if (self->phase == 0) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= 1.0f)
                self->phase = 1;
        } else if (IsInMode(controller, 6)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        UpdateRenderMatrix(state->light);
        break;
    case 4:
        DanceLightEvent_UpdateLight__FP4MobyPfb(state->light, &state->speed, 1);
        if (state->light->flags & 1) {
            VEC4 pos;

            CopyVec4(&pos, &player->matrix.row[3]);
            pos.y = state->light->matrix.row[3].y * 0.5f;
            LookAt(&self->matrix, (const VEC3 *)&pos, &G_UpVector);
        }
        if (self->phase == 0) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= 0.8f) {
                PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
                    player->maxHealth * D_L07_00298F00.damage, 0, 1, &self->matrix.row[3], 0, self, 0);
                self->phase = 1;
            }
        } else if (IsInMode(controller, 6)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        UpdateRenderMatrix(state->light);
        break;
    }
}
