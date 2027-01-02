/* Lvl07Platform_Update__FP4Mobyf -- 2132 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates a turning platform: it waits for its switches, its delay or a trigger, then turns a
 * quarter with a smooth start and end, and waits again.
 * The fourth components of the local matrix rows, and of the scale measured from them, are never
 * set; they are copied to the object with the others.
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

/* Vector, matrix and object types, and the placement of an object by a world matrix. */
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

extern const AVec3 _10AVec3Const$ONE;
extern AVec3 *__aml__5AVec3f(AVec3 *self, float scale);
extern void Dirty__6ApeObj(ApeObj *self);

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

static __inline__ void SyncObject(Moby *moby)
{
    if (moby->object != 0) {
        PlaceObject(moby->object, &moby->mat);
    }
}

typedef struct Trigger Trigger;

typedef struct PlatformConfig {
    float delay;                    /* 0x00 */
    Moby *switches[2];              /* 0x04 */
    unsigned char either;           /* 0x0C */
    unsigned char backwards;        /* 0x0D */
    Trigger *trigger;               /* 0x10 */
    float triggerDelay;             /* 0x14 */
} PlatformConfig;

typedef struct PlatformVars {
    char pad_00[8];
    float triggerTimer;             /* 0x08 */
    unsigned int sound;             /* 0x0C */
} PlatformVars;

extern unsigned int G_invalidSoundHandle;
extern const SOUND_ASSET_HANDLE D_L20_0033AA60;
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int now);
extern int SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(const SOUND_ASSET_HANDLE *sound);
extern unsigned int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC3 *position, float volume, float pitch, int start, float a, float b, float c);
extern int GadgetBotWidgetShared_IsActive__FP4Moby(Moby *moby);
extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const Trigger *trigger);
extern void Lvl07Platform_Rotate__FP4Mobyf(Moby *moby, float angle);

static __inline__ Bool IsClose(float a, float b, float tolerance)
{
    Bool result;

    result.value = __builtin_fabsf(a - b) <= tolerance;
    return result;
}

static __inline__ int IsPast(float time, float delay)
{
    return time >= delay;
}

typedef struct Angle {
    float value;
} Angle;

static __inline__ float Mix(float from, float to, float t)
{
    return (to - from) * t + from;
}

/* Goes from zero to a value, slowly at both ends. The retail code also subtracts and adds the zero it
   starts from. */
static __inline__ float SmoothStep(float to, float t)
{
    float square;

    if (t <= 0.0001f) {
        return 0.0f;
    }
    if (t >= 0.999f) {
        return to;
    }
    square = t * t;
    return Mix(0.0f, to, square * -2.0f * t + square * 3.0f);
}

static __inline__ unsigned char HasReached(float t, float end)
{
    if (IsClose(t, end, 0.00001f).value) {
        return 1;
    }
    return 0;
}

/* Moves the time of a turn one step to an end, and gives the angle of that time. Returns whether
   the end is reached. */
static __inline__ Bool Turn(Angle *out, float to, float *t, float step, int backwards)
{
    Bool done;
    float end;

    if (backwards) {
        end = 0.0f;
        *t -= step;
        if (*t < end) {
            *t = end;
        }
    } else {
        end = 1.0f;
        *t += step;
        if (*t > end) {
            *t = end;
        }
    }
    out->value = SmoothStep(to, *t);
    done.value = HasReached(*t, end);
    return done;
}

/* Plays a sound from a place, unless the one before is not over. */
static __inline__ void PlayAlone(unsigned int *handle, const SOUND_ASSET_HANDLE *sound, Moby *moby)
{
    SOUND_ASSET_HANDLE copy = *sound;
    Bool play;

    play.value = 0;
    if (SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(&copy)) {
        play.value = !SOUND_IsHandleValid__FUi(*handle);
    }
    if (play.value) {
        *handle = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(sound, (VEC3 *)&moby->mat.row[3], 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    }
}

void Lvl07Platform_Update__FP4Mobyf(Moby *moby, float dt)
{
    PlatformConfig *config = moby->config;
    PlatformVars *vars = moby->vars;

    if (moby->state == 0) {
        int active;

        if (SOUND_IsHandleValid__FUi(vars->sound)) {
            SOUND_StopPositionalSound__FUib(vars->sound, 0);
            vars->sound = G_invalidSoundHandle;
        }
        active = 0;
        if (config->switches[0] != 0 || config->switches[1] != 0) {
            if (config->either) {
                unsigned int i;

                for (i = 0; i < 2; i++) {
                    if (config->switches[i] != 0 && GadgetBotWidgetShared_IsActive__FP4Moby(config->switches[i])) {
                        active = 1;
                    }
                }
            } else if (moby->unk_46) {
                active = (unsigned char)(GadgetBotWidgetShared_IsActive__FP4Moby(config->switches[0]) ^ 1);
            } else {
                active = GadgetBotWidgetShared_IsActive__FP4Moby(config->switches[0]);
            }
        } else {
            moby->timer += 1.0f / 25.0f;
            active = IsPast(moby->timer, config->delay);
        }
        if (config->trigger != 0) {
            vars->triggerTimer += 1.0f / 25.0f;
            if (vars->triggerTimer > config->triggerDelay) {
                if (GAMETARGET_CheckInsideTrigger__FPC7Trigger(config->trigger)) {
                    if (config->triggerDelay == 0.0f) {
                        config->trigger = 0;
                    } else {
                        vars->triggerTimer = 0.0f;
                    }
                    active = 1;
                }
            }
        }
        if (active) {
            moby->timer = moby->unk_46 ? 1.0f : 0.0f;
            moby->state = 1;
        }
    } else if (moby->state == 1) {
        Angle angle;
        float target;

        PlayAlone(&vars->sound, &D_L20_0033AA60, moby);
        if (!config->either && config->switches[0] != 0 && !GadgetBotWidgetShared_IsActive__FP4Moby(config->switches[0]) &&
            !moby->unk_46) {
            moby->unk_46 = 1;
        }
        target = 1.57079637f;
        if (config->backwards) {
            target = -1.57079637f;
        }
        if (Turn(&angle, target, &moby->timer, 1.0f / 50.0f, moby->unk_46).value) {
            moby->unk_46 = !moby->unk_46;
            moby->timer = 0.0f;
            moby->state = 0;
        }
        Lvl07Platform_Rotate__FP4Mobyf(moby, angle.value);
    }
    SyncObject(moby);
}
