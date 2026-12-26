/* Lvl07CameraBottom_Update__FP4Mobyf -- 2220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the lower part of a surveillance camera: it turns from side to side around its upper part, lights
 * the ground, and raises the alarm when it sees the player. It notes when the player loses a disguise meanwhile. A
 * camera that was blinded with ink only turns, and drips now and then.
 *
 * As in the retail code, the position is kept aside and put back although this function does not change it in
 * between, and the fourth components of the matrix rows and of the scale measured from them are copied to the model
 * without ever being set.
 *
 * C++ source: the emitter of the ink is a local of its block, and the bytes of the colour use its place on the stack
 * again.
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

typedef union AVec3 {
    u128 q;
    VEC3 v;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];                   /* 0x00 */
} AMtx;

typedef struct Color { unsigned char r, g, b, a; } Color;

typedef struct ApeDef {
    char pad_00[0x60];
    int kind;                       /* 0x60 */
} ApeDef;

typedef struct ApeObj {
    char pad_00[0xC];
    void *vtable;                   /* 0x0C */
    AMtx matrix;                    /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                    /* 0x90 */
    unsigned long flags : 34;       /* 0xA0 */
    unsigned long hasScale : 1;
    unsigned long moreFlags : 6;
    unsigned long opacity : 8;
    unsigned long lastFlags : 15;
    char pad_A8[0x24];
    ApeDef *def;                    /* 0xCC */
    char pad_D0[0x48];
    int lightMask;                  /* 0x118 */
    char pad_11C[0x14];
    Color tint;                     /* 0x130 */
} ApeObj;

extern "C" const AVec3 _10AVec3Const$ONE;
extern "C" AVec3 *__aml__5AVec3f(AVec3 *self, float scale);
extern "C" void Dirty__6ApeObj(ApeObj *self);

static __inline__ AVec3 *Row(const AMtx *self, int i)
{
    return (AVec3 *)&self->row[i];
}

static __inline__ void SetVector(AVec3 *out, float x, float y, float z)
{
    out->v.x = x;
    out->v.y = y;
    out->v.z = z;
}

static __inline__ void SetFrom(AVec3 *out, const VEC4 *in)
{
    SetVector(out, in->x, in->y, in->z);
}

static __inline__ void SetMatrix(AMtx *out, const MATRIX4 *in)
{
    SetFrom(Row(out, 0), &in->row[0]);
    SetFrom(Row(out, 1), &in->row[1]);
    SetFrom(Row(out, 2), &in->row[2]);
    SetFrom(Row(out, 3), &in->row[3]);
}

static __inline__ void CopyMatrix(AMtx *out, const AMtx *in)
{
    u128 r0 = in->row[0].q;
    u128 r1 = in->row[1].q;
    u128 r2 = in->row[2].q;
    u128 r3 = in->row[3].q;

    out->row[0].q = r0;
    out->row[1].q = r1;
    out->row[2].q = r2;
    out->row[3].q = r3;
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Unit(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsNear(float a, float b, float tolerance)
{
    Bool result;

    result.value = EeAbs(a - b) < tolerance;
    return result;
}

static __inline__ Bool IsNearVec3(const AVec3 *a, const AVec3 *b, float tolerance)
{
    Bool result;

    result.value = IsNear(a->v.x, b->v.x, tolerance).value && IsNear(a->v.y, b->v.y, tolerance).value &&
                   IsNear(a->v.z, b->v.z, tolerance).value;
    return result;
}

static __inline__ void SetScale(ApeObj *self, const AVec3 *scale)
{
    self->scale.q = scale->q;
    self->hasScale = !IsNearVec3(&self->scale, &_10AVec3Const$ONE, 0.00001f).value;
    Dirty__6ApeObj(self);
}

static __inline__ void SetObjectMatrix(ApeObj *self, const AMtx *matrix)
{
    CopyMatrix(&self->matrix, matrix);
    Dirty__6ApeObj(self);
}

/* Splits the length of the axes from the matrix: the object keeps the two apart. */
static __inline__ void PlaceObject(ApeObj *self, const MATRIX4 *world)
{
    AVec3 scale;
    AMtx matrix;
    AMtx copy;
    int scaled = 0;

    SetMatrix(&copy, world);
    CopyMatrix(&matrix, &copy);
    scale.v.x = Dot(Row(&matrix, 0), Row(&matrix, 0));
    scale.v.y = Dot(Row(&matrix, 1), Row(&matrix, 1));
    scale.v.z = Dot(Row(&matrix, 2), Row(&matrix, 2));
    if (EeAbs(scale.v.x - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.x = EeSqrt(scale.v.x);
        Unit(Row(&matrix, 0));
    }
    if (EeAbs(scale.v.y - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.y = EeSqrt(scale.v.y);
        Unit(Row(&matrix, 1));
    }
    if (EeAbs(scale.v.z - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.z = EeSqrt(scale.v.z);
        Unit(Row(&matrix, 2));
    }
    if (scaled) {
        SetScale(self, &scale);
    } else if (self->def->kind == 0x6B11F90E) {
        SetScale(self, &_10AVec3Const$ONE);
    }
    SetObjectMatrix(self, &matrix);
}

typedef struct Moby {
    MATRIX4 mat;                    /* 0x00 */
    void *cls;                      /* 0x40 */
    char unk_44;
    unsigned char state;            /* 0x45 */
    unsigned char unk_46;           /* 0x46 */
    unsigned char unk_47;
    ApeObj *mesh;                   /* 0x48 */
    ApeObj *object;                 /* 0x4C */
    int unk_50;
    void *config;                   /* 0x54 */
    void *vars;                     /* 0x58 */
    int unk_5C[2];
    int flags;                      /* 0x64 */
    unsigned int color;             /* 0x68 */
    unsigned int shownColor;        /* 0x6C */
    float timer;                    /* 0x70 */
    unsigned short lights;          /* 0x74 */
    unsigned short unk_76;
    unsigned char unk_78;           /* 0x78 */
    char unk_79[2];
    unsigned char section;          /* 0x7B */
    int unk_7C;
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    int words[2];
} SOUND_ASSET_HANDLE;

extern "C" unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int positional, float range, unsigned char flags, int looped);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

typedef struct CameraConfig {
    Moby *alert;                    /* 0x00 */
    float limitIdle;                /* 0x04 */
    float limit;                    /* 0x08 */
    float period;                   /* 0x0C */
    float speed;                    /* 0x10 */
} CameraConfig;

typedef struct Flashlight Flashlight;

typedef struct Alert_Data {
    char pad_00[0x10];
    int level;                      /* 0x10 */
} Alert_Data;

typedef struct CameraVars {
    char pad_00[8];
    Moby *top;                      /* 0x08 */
    Flashlight *light;              /* 0x0C */
    char pad_10[0xC];
    float angle;                    /* 0x1C */
    char unk_20;
    unsigned char turnsUp;          /* 0x21 */
    unsigned char gooped;           /* 0x22 */
    unsigned char brokeDisguise;    /* 0x23 */
    int unk_24;
    Alert_Data alert;               /* 0x28 */
} CameraVars;

typedef struct PLAYER {
    char pad_000[0x268];
    int flags;                      /* 0x268 */
} PLAYER;

typedef struct InkDripEmitter {
    VEC3 position;                  /* 0x00 */
    VEC3 direction;                 /* 0x0C */
    int collideMask;                /* 0x18 */
    int ignoreMask;                 /* 0x1C */
    const void *config;             /* 0x20 */
} InkDripEmitter;

extern "C" PLAYER *g_pActivePlayer;
extern "C" const VEC4 G_UpVector;
extern "C" const VEC3 G_DownVector;
extern "C" const SOUND_ASSET_HANDLE D_L01_003B07E0;
extern "C" const char D_L01_002ACD38[];
extern "C" const char D_L01_002ACD68[];
extern "C" int rand(void);
extern "C" float sqrtf(float x);
extern "C" void VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f(VEC4 *out, const VEC4 *from, VEC4 *to, float angle);
extern "C" int MOBY_RegisterPreDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(Moby *moby, void (*callback)(Moby *moby), unsigned int stage);
extern "C" void Lvl07CameraBottom_PreDrawCallback__FP4Moby(Moby *moby);
extern "C" void Lvl07CameraBottom_UpdateFlashlight__FP4Moby(Moby *moby);
extern "C" int Lvl07CameraBottom_CanSeePlayer__FP4Moby(Moby *moby);
extern "C" void Alert_SetAlerted__FP4MobyPC4VEC3(Moby *moby, const VEC3 *position);
extern "C" void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(Moby *alert, Moby *moby, Alert_Data *data, int level, const VEC3 *position);
extern "C" int Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(Moby *alert, Moby *moby, const void *config, Alert_Data *data, const MATRIX4 *mat, unsigned int flags);
extern "C" void Flashlight_SetColor__FP10FlashlightUi(Flashlight *light, unsigned int color);
extern "C" void InkDrip_Emit__FPC14InkDripEmitteri(const InkDripEmitter *emitter, int count);

static __inline__ int IsAlerted(int level)
{
    return level == 3;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Normalize(VEC4 *v)
{
    float s = 1.0f / Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x = s * v->x;
    v->y = s * v->y;
    v->z = s * v->z;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void SetColor(Color *color, unsigned int value)
{
    color->r = value;
    color->g = value >> 8;
    color->b = value >> 16;
    color->a = value >> 24;
}

extern "C" void Lvl07CameraBottom_Update__FP4Mobyf(Moby *moby, float dt)
{
    VEC3 position;
    CameraConfig *config = (CameraConfig *)moby->config;
    CameraVars *vars = (CameraVars *)moby->vars;
    float limit;

    CopyVec3(&position, (VEC3 *)&moby->mat.row[3]);
    moby->timer += dt;
    if (moby->timer >= config->period) {
        vars->turnsUp ^= 1;
        moby->timer = 0.0f;
    }
    limit = moby->state == 0 ? config->limitIdle : config->limit;
    if (vars->turnsUp) {
        vars->angle += config->speed;
        if (vars->angle > limit) {
            vars->angle = limit;
        }
    } else {
        vars->angle -= config->speed;
        if (vars->angle < -limit) {
            vars->angle = -limit;
        }
    }
    VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f(&moby->mat.row[2], &vars->top->mat.row[2], &moby->mat.row[0], vars->angle);
    Normalize(&moby->mat.row[2]);
    CopyVec4(&moby->mat.row[1], &G_UpVector);
    Cross(&moby->mat.row[0], &moby->mat.row[1], &moby->mat.row[2]);
    CopyVec3((VEC3 *)&moby->mat.row[3], &position);
    if (!vars->gooped) {
        int wasDisguised;

        MOBY_RegisterPreDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(moby, Lvl07CameraBottom_PreDrawCallback__FP4Moby, 1);
        Lvl07CameraBottom_UpdateFlashlight__FP4Moby(moby);
        wasDisguised = (g_pActivePlayer->flags >> 1) & 1;
        if (Lvl07CameraBottom_CanSeePlayer__FP4Moby(moby)) {
            if (!IsAlerted(vars->alert.level)) {
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L01_003B07E0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            }
            Alert_SetAlerted__FP4MobyPC4VEC3(config->alert, (VEC3 *)&moby->mat.row[3]);
            Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(config->alert, moby, &vars->alert, 3, 0);
        }
        Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(config->alert, moby, D_L01_002ACD38, &vars->alert, &moby->mat, 8);
        if (wasDisguised && ((g_pActivePlayer->flags >> 1) & 1) == 0) {
            vars->brokeDisguise = 1;
        }
        if (vars->light != 0) {
            if (vars->alert.level == 3) {
                Flashlight_SetColor__FP10FlashlightUi(vars->light, 0xCC6666FF);
            } else {
                Flashlight_SetColor__FP10FlashlightUi(vars->light, 0xCCCCCCCC);
            }
        }
    } else if ((float)rand() * (1.0f / 2147483648.0f) <= 0.05f) {
        InkDripEmitter emitter;

        CopyVec3(&emitter.position, (VEC3 *)&moby->mat.row[3]);
        emitter.position.y += -0.1f;
        CopyVec3(&emitter.direction, &G_DownVector);
        emitter.config = D_L01_002ACD68;
        emitter.collideMask = 0x829;
        emitter.ignoreMask = 0;
        InkDrip_Emit__FPC14InkDripEmitteri(&emitter, 2);
    }
    if (moby->object != 0) {
        int lights;

        PlaceObject(moby->object, &moby->mat);
        {
            Color bytes;
            Color tint;

            SetColor(&bytes, moby->shownColor);
            tint = bytes;
            moby->object->tint = tint;
        }
        lights = ~moby->lights;
        if (lights != 0) {
            moby->object->lightMask = lights;
        }
    }
}
