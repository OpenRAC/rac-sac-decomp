/* DamLawnmower_Update__FP4Mobyf -- 3924 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Drives the lawnmower of the dam. While it runs, the direction of the pad turns it, it moves on,
 * is kept out of the areas it must avoid and inside its mesh, carries the active player along, hurts
 * what it meets, and smokes on and off. For a moment after it has destroyed a cactus pirate it throws
 * out debris, half of it in the colors of that kind of pirate, and more smoke. It flashes near the end
 * of its time and stops after it.
 *
 * The fourth components of the local matrix rows, and of the two local scales, are never set; they are
 * copied to the object with the others. Mode 0 has its own, empty case. As in the retail code, the x and
 * z of the point ahead are first set to zero, and the places of the debris and of the smoke are stored
 * after each step of their sum; these values are overwritten before anything reads them.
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

typedef struct VEC2 { float x, y; } VEC2;
typedef struct SoundHandle { unsigned int id; } SoundHandle;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct DamLawnmowerState {
    VEC3 heading;                   /* 0x00 */
    VEC3 wantedHeading;             /* 0x0C */
    float turnSpeed;                /* 0x18 */
    char pad_1C[4];
    float turnAccel;                /* 0x20 */
    char pad_24[0xC];
    float speed;                    /* 0x30 */
    unsigned int meshId;            /* 0x34 */
    float hurtTime;                 /* 0x38 time left to throw out debris */
    int kind;                       /* 0x3C kind of the pirate destroyed last */
    SoundHandle engineSound;        /* 0x40 */
    SoundHandle hurtSound;          /* 0x44 */
    SoundHandle endSound;           /* 0x48 */
} DamLawnmowerState;

typedef struct Moby {
    MATRIX4 mat;                    /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[6];
    ApeObj *object;                 /* 0x4C */
    char pad_50[8];
    DamLawnmowerState *state;       /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct SpringParams { float acceleration, deceleration, maxSpeed; } SpringParams;
typedef struct GENPAR_UVColorRotVelGravConfig { char data[0x54]; } GENPAR_UVColorRotVelGravConfig;

typedef struct GENPAR_PointVolume {
    VEC3 center;                    /* 0x00 */
} GENPAR_PointVolume;

/* The two colors are set again before each emission. */
typedef struct DEBRIS_Config {
    char pad_00[0x28];
    unsigned int startColor;        /* 0x28 */
    unsigned int endColor;          /* 0x2C */
    char pad_30[4];
} DEBRIS_Config;

typedef struct ColorPair {
    unsigned int start;             /* 0x00 */
    unsigned int end;               /* 0x04 */
} ColorPair;

typedef struct DEBRIS_PlaneEmitter {
    VEC3 center;                    /* 0x00 */
    VEC3 velocity;                  /* 0x0C */
    const MATRIX4 *matrix;          /* 0x18 */
    float cosine0;                  /* 0x1C */
    float cosine1;                  /* 0x20 */
    float height;                   /* 0x24 */
    const DEBRIS_Config *config;    /* 0x28 */
} DEBRIS_PlaneEmitter;

typedef struct ParticleSystem { int id; } ParticleSystem;
typedef struct PlayerRef { struct PLAYER *player; } PlayerRef;
typedef struct FloatRef { float value; } FloatRef;
typedef struct MobyFlashParams { float value[4]; } MobyFlashParams;
extern PlayerRef g_pActivePlayer;
extern unsigned int g_frameCount;
extern const VEC3 g_zeroVec3;
extern const MobyFlashParams G_MobyFlash_DefaultParams;
extern const SOUND_ASSET_HANDLE D_L27_00340FA0[5];
extern const SpringParams D_L27_00242828;
/* place of the smoke */
extern const VEC3 D_L27_00242838;
/* place of the debris */
extern const VEC3 D_L27_00242848;
/* place of the player */
extern VEC3 D_L27_00242858;
extern const ColorPair D_L27_00242888;
extern const ColorPair D_L27_00242890[];
extern ParticleSystem D_L27_0020B748;
extern ParticleSystem D_L27_0020B74C;
extern ParticleSystem D_L27_0020B750;
extern FloatRef D_L27_0020B758;
extern GENPAR_UVColorRotVelGravConfig D_L27_0020B760;
extern DEBRIS_Config D_L27_0020B7B8;
extern DEBRIS_Config D_L27_0020B7F0;
extern GENPAR_UVColorRotVelGravConfig D_L27_0020B828;
extern float sqrtf(float x);
extern void DamLawnmower_ForceStop__Fv(void);
extern void DamLawnmower_UpdatePlayerInput__FP4Moby(Moby *moby);
extern void DamLawnmower_FindThingsAndHurtThem__FP4Moby(Moby *moby);
extern const Moby *DamController_GetLawnmowerAvoids__Fv(void);
extern int TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(const Moby *triggers, VEC4 *point);
extern unsigned char NAVMESH_ClampPointInsideMesh__FUiP4VEC3(unsigned int mesh, VEC3 *point);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(MATRIX4 *matrix, float *speed, float *accel,
    const VEC3 *dir, const SpringParams *params);
extern void GCP_SetMatrix__FP6PLAYERPC7MATRIX4(struct PLAYER *player, const MATRIX4 *matrix);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, unsigned char restart, unsigned char loop, float start);
extern void MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(Moby *moby, unsigned int color, const MobyFlashParams *params, int flag);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int now);
extern void SOUND_SetPosition__FUiPC4VEC3(unsigned int handle, const VEC4 *pos);
extern unsigned int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC4 *pos,
    float volume, float pitch, int a, float b, float c, float d);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int a, float b, unsigned char number, int flag);
extern void EmitParticles__FiPC19DEBRIS_PlaneEmitteriff(int system, const DEBRIS_PlaneEmitter *emitter,
    int count, float start, float end);
extern void GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC18GENPAR_PointVolumePC4VEC3iff(
    int system, const GENPAR_UVColorRotVelGravConfig *config, const GENPAR_PointVolume *volume,
    const VEC3 *velocity, int count, float time, float timeStep);

/* Scales the ground part of a vector to the given length. */
static __inline__ void SetLengthXZ(VEC3 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (scale < 9.5367431640625e-07f) {
        return;
    }
    scale = length / sqrtf(scale);
    v->x = scale * v->x;
    v->z = scale * v->z;
}

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void NegateVec4(VEC4 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
    out->w = 0.0f;
}

static __inline__ void ScaleVec(VEC3 *out, const VEC4 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

/* out = a + b * scale */
static __inline__ void AddScaled(VEC3 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void AccumulateScaled(VEC3 *out, const VEC4 *b, float scale)
{
    out->x += b->x * scale;
    out->y += b->y * scale;
    out->z += b->z * scale;
}

/* A point of the space of the matrix. */
static __inline__ void LocalPoint(VEC3 *out, const MATRIX4 *m, const VEC3 *offset)
{
    AddScaled(out, &m->row[3], &m->row[0], offset->x);
    AccumulateScaled(out, &m->row[1], offset->y);
    AccumulateScaled(out, &m->row[2], offset->z);
}

static __inline__ void GetXZ(VEC2 *out, const VEC4 *in) { out->x = in->x; out->y = in->z; }
static __inline__ void SetXZ4(VEC4 *out, const VEC2 *in) { out->x = in->x; out->z = in->y; }
static __inline__ void SetXZ3(VEC3 *out, const VEC2 *in) { out->x = in->x; out->z = in->y; }

static __inline__ void AddScaledXZ(VEC4 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void SubtractXZ(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

/* The matrix m moved by an offset in its own space. */
static __inline__ void LocalSeat(MATRIX4 *out, const MATRIX4 *m, const VEC3 *offset)
{
    float r2x = m->row[2].x;
    float r2y = m->row[2].y;
    float r2z = m->row[2].z;
    float r0x = m->row[0].x;
    float r0y = m->row[0].y;
    float r0z = m->row[0].z;
    float r1x = m->row[1].x;
    float r1y = m->row[1].y;
    float r1z = m->row[1].z;
    float r3x = m->row[3].x;
    float r3y = m->row[3].y;
    float r3z = m->row[3].z;
    float x0 = r3x + r0x * offset->x;
    float z0 = r3z + r0z * offset->x;
    float y0 = r3y + r0y * offset->x;
    float x1 = x0 + r1x * offset->y;
    float z1 = z0 + r1z * offset->y;
    float y1 = y0 + r1y * offset->y;
    float x2 = x1 + r2x * offset->z;
    float z2 = z1 + r2z * offset->z;
    float y2 = y1 + r2y * offset->z;

    out->row[2].w = m->row[2].w;
    out->row[0].w = m->row[0].w;
    out->row[1].w = m->row[1].w;
    out->row[3].x = x2;
    out->row[3].w = m->row[3].w;
    out->row[2].x = m->row[2].x;
    out->row[2].y = m->row[2].y;
    out->row[2].z = m->row[2].z;
    out->row[0].x = m->row[0].x;
    out->row[0].y = m->row[0].y;
    out->row[0].z = m->row[0].z;
    out->row[1].x = m->row[1].x;
    out->row[1].y = m->row[1].y;
    out->row[1].z = m->row[1].z;
    out->row[3].y = y2;
    out->row[3].z = z2;
}

static __inline__ void SetUniformScale(ApeObj *self, float value)
{
    AVec3 scale;

    SetVector(&scale, value, value, value);
    SetScale(self, &scale);
}

void DamLawnmower_Update__FP4Mobyf(Moby *moby, float dt)
{
    DamLawnmowerState *state = moby->state;

    switch (moby->mode) {
    case 0:
        break;
    case 1: {
        VEC2 heading;

        moby->timer += 1.0f / 25.0f;
        if (moby->timer >= 45.0f) {
            DamLawnmower_ForceStop__Fv();
            return;
        }
        if (moby->timer >= 40.0f) {
            if (SOUND_IsHandleValid__FUi(state->engineSound.id)) {
                SOUND_StopPositionalSound__FUib(state->engineSound.id, 0);
            }
            if (!SOUND_IsHandleValid__FUi(state->endSound.id)) {
                state->endSound.id = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L27_00340FA0[3], 1.0f, 1.0f, 1, 1.0f, 0, 0);
            }
            if ((g_frameCount & 0xF) == 0) {
                MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(moby, 0xFF0000FF, &G_MobyFlash_DefaultParams, 0);
            }
        } else if (!SOUND_IsHandleValid__FUi(state->engineSound.id)) {
            state->engineSound.id = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L27_00340FA0[0], &moby->mat.row[3],
                1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        } else {
            SOUND_SetPosition__FUiPC4VEC3(state->engineSound.id, &moby->mat.row[3]);
        }
        if (MOBY_GetMobyAnim__FPC4Moby(moby) != 2 && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.125f, 0, 1, 0.0f);
        }
        state->speed += 15.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
        if (state->speed > 15.0f * (1.0f / 25.0f)) {
            state->speed = 15.0f * (1.0f / 25.0f);
        }
        GetXZ(&heading, &moby->mat.row[2]);
        DamLawnmower_UpdatePlayerInput__FP4Moby(moby);
        AddScaledXZ(&moby->mat.row[3], &moby->mat.row[3], &moby->mat.row[2], state->speed);
        {
            VEC4 next = { 0.0f, moby->mat.row[3].y, 0.0f, 1.0f };
            MATRIX4 seat;

            AddScaledXZ(&next, &moby->mat.row[3], &moby->mat.row[2], 4.0f);
            if (TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(DamController_GetLawnmowerAvoids__Fv(), &next)) {
                SubtractXZ(&state->wantedHeading, &next, &moby->mat.row[3]);
                SetLengthXZ(&state->wantedHeading, 1.0f);
                GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(&moby->mat, &state->turnSpeed, &state->turnAccel, &state->wantedHeading, &D_L27_00242828);
                AddScaledXZ(&moby->mat.row[3], &next, &moby->mat.row[2], -4.0f);
            }
            if (NAVMESH_ClampPointInsideMesh__FUiP4VEC3(state->meshId, (VEC3 *)&next)) {
                SetXZ4(&moby->mat.row[2], &heading);
                SetXZ3(&state->heading, &heading);
                SubtractXZ(&state->wantedHeading, &next, &moby->mat.row[3]);
                SetLengthXZ(&state->wantedHeading, 1.0f);
                GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(&moby->mat, &state->turnSpeed, &state->turnAccel, &state->wantedHeading, &D_L27_00242828);
                NAVMESH_ClampPointInsideMesh__FUiP4VEC3(state->meshId, (VEC3 *)&moby->mat.row[3]);
                moby->mat.row[3].y = 5.0f;
            }
            LocalSeat(&seat, &moby->mat, &D_L27_00242858);
            GCP_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer.player, &seat);
            DamLawnmower_FindThingsAndHurtThem__FP4Moby(moby);
            state->hurtTime -= 1.0f / 25.0f;
            if (state->hurtTime >= 0.0f) {
                if (!SOUND_IsHandleValid__FUi(state->hurtSound.id)) {
                    state->hurtSound.id = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L27_00340FA0[4], 1.0f, 1.0f, 1, 1.0f, 0, 0);
                }
                {
                    GENPAR_PointVolume place;
                    MATRIX4 plane;
                    DEBRIS_PlaneEmitter emitter;
                    VEC3 velocity;

                    D_L27_0020B7B8.startColor = D_L27_00242888.start;
                    D_L27_0020B7B8.endColor = D_L27_00242888.end;
                    CopyVec4(&plane.row[3], &moby->mat.row[3]);
                    NegateVec4(&plane.row[0], &moby->mat.row[2]);
                    CopyVec4(&plane.row[1], &moby->mat.row[1]);
                    CopyVec4(&plane.row[2], &moby->mat.row[0]);
                    emitter.config = &D_L27_0020B7B8;
                    LocalPoint(&emitter.center, &moby->mat, &D_L27_00242848);
                    emitter.height = moby->mat.row[3].y;
                    CopyVec3(&emitter.velocity, &g_zeroVec3);
                    emitter.matrix = &plane;
                    emitter.cosine0 = 0.98f;
                    emitter.cosine1 = 0.99f;
                    EmitParticles__FiPC19DEBRIS_PlaneEmitteriff(D_L27_0020B74C.id, &emitter, 10, 0.0f, 1.0f);
                    D_L27_0020B7F0.startColor = D_L27_00242890[state->kind].start;
                    D_L27_0020B7F0.endColor = D_L27_00242890[state->kind].end;
                    emitter.config = &D_L27_0020B7F0;
                    EmitParticles__FiPC19DEBRIS_PlaneEmitteriff(D_L27_0020B74C.id, &emitter, 10, 0.0f, 1.0f);
                    CopyVec3(&place.center, (const VEC3 *)&plane.row[3]);
                    place.center.y += 1.0f;
                    ScaleVec(&velocity, &moby->mat.row[0], 0.75f);
                    GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC18GENPAR_PointVolumePC4VEC3iff(
                        D_L27_0020B750.id, &D_L27_0020B828, &place, &velocity, 1, 0.0f, 0.0f);
                }
            } else if (SOUND_IsHandleValid__FUi(state->hurtSound.id)) {
                SOUND_StopPositionalSound__FUib(state->hurtSound.id, 0);
            }
            if ((g_frameCount & 0x1F) <= 0x10) {
                GENPAR_PointVolume place;
                VEC3 velocity;

                LocalPoint(&place.center, &moby->mat, &D_L27_00242838);
                ScaleVec(&velocity, &moby->mat.row[0], -0.1f);
                GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC18GENPAR_PointVolumePC4VEC3iff(
                    D_L27_0020B748.id, &D_L27_0020B760, &place, &velocity, 1, 0.0f, 0.0f);
            }
        }
        break;
    }
    }
    if (moby->object != 0) {
        PlaceObject(moby->object, &moby->mat);
        SetUniformScale(moby->object, D_L27_0020B758.value);
    }
}
